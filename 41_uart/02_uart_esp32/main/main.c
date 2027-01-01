#include <stdint.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "led_strip.h"
#include "portmacro.h"
#include "protocol.h"
#include "button_fsm.h"

static const char* TAG = "esp32s3";
#define BLINK_GPIO 48

#define BUTTON_PIN GPIO_NUM_0
#define BUTTON_POLL_MS 10

#define UART_PORT UART_NUM_1
#define UART_PIN_RX 16
#define UART_PIN_TX 15

static uint8_t s_led_state = 0;
static led_strip_handle_t s_led_strip;

static button_fsm_t s_btn_fsm = {0};

static const uint32_t s_uart_buffer_size = (1024 * 2);
QueueHandle_t uart_rx_queue;

static void send_led_state(void* ctx)
{
    s_led_state = !s_led_state;
    packet_t pkt_tx = {
        .magic = PACKET_MAGIC,
        .cmd = CMD_LED_SET_STATE,
        .data = s_led_state == LED_ON ? LED_ON : LED_OFF,
    };
    packet_calc_crc(&pkt_tx);

    if (uart_write_bytes(UART_PORT, (const void*)&pkt_tx, sizeof(pkt_tx)) != -1)
        ESP_LOGI(TAG, "data sent: [magic: %04x | cmd: %02x | data: %02x | crc: %04x]",
                 pkt_tx.magic, pkt_tx.cmd, pkt_tx.data, pkt_tx.crc);
    else
        ESP_LOGE(TAG, "failed to send data");
}

static void set_led_state(uint8_t state)
{
    if (state == 1u)
    {
        led_strip_set_pixel(s_led_strip, 0, 11, 109, 0);
        led_strip_refresh(s_led_strip);
    }
    else
    {
        led_strip_clear(s_led_strip);
    }
}

static void configure_button(void)
{
    gpio_config_t btn_cfg = {
        .pin_bit_mask = 1LL << BUTTON_PIN,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_ERROR_CHECK(gpio_config(&btn_cfg));

    button_fsm_init(&s_btn_fsm);
    button_fsm_register_callback(&s_btn_fsm, BUTTON_EVENT_SHORT, &send_led_state);
}

static void configure_uart(void)
{
    uart_config_t uart_config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };

    ESP_ERROR_CHECK(uart_driver_install(UART_PORT, s_uart_buffer_size, s_uart_buffer_size, 20, &uart_rx_queue, 0));
    ESP_ERROR_CHECK(uart_param_config(UART_PORT, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(UART_PORT, UART_PIN_RX, UART_PIN_TX,
                                 UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE,
                                 UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
}

static void uart_process_event_task(void* pvParameters)
{
    uart_event_t event;
    uint8_t data[6] = {0};
    int32_t len = 0;

    for (;;)
    {
        if (xQueueReceive(uart_rx_queue, (void*)&event, (TickType_t)portMAX_DELAY))
        {
            switch (event.type)
            {
            case UART_DATA:
                // TODO: probably better to read as stream, one byte at a time
                len = uart_read_bytes(UART_PORT, (void*)data, 2, portMAX_DELAY);
                if (len == -1)
                {
                    ESP_LOGE(TAG, "error reading uart");
                    memset(data, 0, sizeof(data));
                    uart_flush_input(UART_PORT);
                }
                if (len == 2)
                {
                    if (data[0] == 0xCD && data[1] == 0xAB)
                    {
                        // read last 4 bytes with actual payload
                        // NOTE: don't forget to offset data
                        // NOTE: better set flag/add to separate queue to process later
                        len = uart_read_bytes(UART_PORT, (void*)(data + 2), 4, portMAX_DELAY);
                        if (len == 4)
                        {
                            packet_t* pkt = (packet_t*)data;
                            ESP_LOGI(TAG, "received data: [magic: %04x | cmd: %02x | data: %02x | crc: %04x]",
                                     pkt->magic, pkt->cmd, pkt->data, pkt->crc);

                            if (packet_check_crc(pkt))
                                set_led_state(pkt->data == LED_ON);
                            memset(data, 0, sizeof(data));
                        }
                    }
                    else
                    {
                        memset(data, 0, sizeof(data));
                        // it feels like overkill, but if other side spams data,
                        // then it seems internal buffer(?) becomes corrupted
                        // e.g. if stm32 is flashed during work,
                        // some data are quickly sent here and then esp32 doesn't show expected data
                        uart_flush_input(UART_PORT);
                    }
                }
                break;
            case UART_FIFO_OVF:
            case UART_BUFFER_FULL:
                uart_flush_input(UART_PORT);
                xQueueReset(uart_rx_queue);
                break;
            default:
            }
        }
    }

    // vTaskDelete(NULL);
}

static void configure_led(void)
{
    led_strip_config_t strip_config = {
        .strip_gpio_num = BLINK_GPIO,
        .max_leds = 1,
    };
    led_strip_rmt_config_t rmt_config = {
        .resolution_hz = 10 * 1000 * 1000,
        .flags.with_dma = false,
    };
    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &s_led_strip));
    led_strip_clear(s_led_strip);
}

void app_main(void)
{
    esp_log_level_set(TAG, ESP_LOG_INFO);
    configure_uart();
    configure_led();
    configure_button();

    xTaskCreate(uart_process_event_task, "uart_event_task", 4096, NULL, 12, NULL);

    const TickType_t interval = pdMS_TO_TICKS(BUTTON_POLL_MS);
    TickType_t last_update = xTaskGetTickCount();
    while (1)
    {
        const bool raw = gpio_get_level(BUTTON_PIN) == 0;
        button_fsm_poll(&s_btn_fsm, raw, esp_timer_get_time(), NULL);
        xTaskDelayUntil(&last_update, interval);
    }
}
