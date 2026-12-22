#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
// #include <esp_err.h>
#include <driver/ledc.h>
#include <esp_adc/adc_oneshot.h>
#include <esp_adc/adc_cali.h>
#include <esp_adc/adc_cali_scheme.h>
#include <esp_log.h>

#define ADC_CHANNEL         ADC_CHANNEL_8   // Pin 9
#define ADC_UNIT            ADC_UNIT_1
#define ADC_ATTEN           ADC_ATTEN_DB_12
#define ADC_BITWIDTH        ADC_BITWIDTH_12

#define SERVO_PIN           14
#define SERVO_FREQ          50
#define SERVO_PERIOD_US     1000000/SERVO_FREQ
#define SERVO_RESOLUTION    LEDC_TIMER_12_BIT
#define SERVO_MAX_DUTY      ((1 << SERVO_RESOLUTION) - 1)
#define SERVO_UNIT          LEDC_TIMER_0
#define SERVO_CHANNEL       LEDC_CHANNEL_0

#define SUPERLOOP_DELAY     100

// Calibration variables
#define SERVO_MIN_DEG       10
#define SERVO_MAX_DEG       170

#define SERVO_MIN_US        500
#define SERVO_MAX_US        2500

#define LDR_MIN_VALUE       50
#define LDR_MAX_VALUE       3000

adc_oneshot_unit_handle_t adc_handle;
adc_cali_handle_t cali_handle;

static const char *TAG = "Mini Project";

#define SMA_SIZE 10
typedef struct
{
    uint16_t samples[SMA_SIZE];
    uint32_t sum;
    size_t write_index;
    size_t count;
} sma_t;

static sma_t sma = {0};

uint16_t sma_sample(sma_t *const sma, const uint16_t new_value)
{
    if (sma == NULL) return 0;

    if (sma->count == SMA_SIZE)
    {
        sma->sum -= sma->samples[sma->write_index];
    }
    else
    {
        ++sma->count;
    }

    sma->samples[sma->write_index] = new_value;
    sma->sum += new_value;
    sma->write_index = (sma->write_index + 1) % SMA_SIZE;
    uint16_t avg_value = (uint16_t)(sma->sum / sma->count);
    return avg_value;
}

static void ldr_init(void)
{
    adc_oneshot_unit_init_cfg_t unit_config = {
        .unit_id = ADC_UNIT,
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&unit_config, &adc_handle));

    adc_oneshot_chan_cfg_t channel_config = {
        .atten = ADC_ATTEN,
        .bitwidth = ADC_BITWIDTH,
    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(
        adc_handle,
        ADC_CHANNEL,
        &channel_config
    ));

    adc_cali_curve_fitting_config_t cfg = {
        .unit_id = ADC_UNIT,
        .chan = ADC_CHANNEL,
        .atten = ADC_ATTEN,
        .bitwidth = ADC_BITWIDTH,
    };
    ESP_ERROR_CHECK(adc_cali_create_scheme_curve_fitting(&cfg, &cali_handle));
}

static void servo_init(void)
{
    ledc_timer_config_t timer_config = {
        .speed_mode       = LEDC_LOW_SPEED_MODE,
        .timer_num        = SERVO_UNIT,
        .duty_resolution  = SERVO_RESOLUTION,
        .freq_hz          = SERVO_FREQ,
        .clk_cfg          = LEDC_AUTO_CLK
    };
    ESP_ERROR_CHECK(ledc_timer_config(&timer_config));

    ledc_channel_config_t channel_config = {
        .speed_mode     = LEDC_LOW_SPEED_MODE,
        .channel        = SERVO_CHANNEL,
        .timer_sel      = SERVO_UNIT,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = SERVO_PIN,
        .duty           = 0
    };
    ESP_ERROR_CHECK(ledc_channel_config(&channel_config));
}

static int val_clamp(int value, int val_min, int val_max)
{
    if (value < val_min) return val_min;
    if (value > val_max) return val_max;
    return value;
}

static int map(int value, int in_min, int in_max, int out_min, int out_max)
{
    if (in_min == in_max) return out_max;
    value = val_clamp(value, in_min, in_max);
    return out_min + (value - in_min) * (out_max - out_min) / (in_max - in_min);
}

static int voltage_to_angle(int value)
{
    return map(value, LDR_MIN_VALUE, LDR_MAX_VALUE, SERVO_MIN_DEG, SERVO_MAX_DEG);
}

static int32_t angle_to_us(int angle)
{
    return map(angle, SERVO_MIN_DEG, SERVO_MAX_DEG, SERVO_MIN_US, SERVO_MAX_US);
}

static void set_servo_angle(int voltage)
{
    voltage = val_clamp(voltage, LDR_MIN_VALUE, LDR_MAX_VALUE);
    int angle = voltage_to_angle(voltage);
    int32_t pulse_us = angle_to_us(angle);
    uint32_t duty = SERVO_MAX_DUTY * pulse_us / SERVO_PERIOD_US;

    printf("angle = %d\n", angle);
    printf("pulse_us = %d\n", pulse_us);
    printf("Duty = %u\n", duty);

    ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, SERVO_CHANNEL, duty));
    ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, SERVO_CHANNEL));
}

void app_main(void)
{
    ldr_init();
    servo_init();

    int raw;
    int mv;

    while(1)
    {
        ESP_ERROR_CHECK(adc_oneshot_read(adc_handle, ADC_CHANNEL, &raw));
        ESP_ERROR_CHECK(adc_cali_raw_to_voltage(cali_handle, raw, &mv));

        printf("Raw ADC Value: %d\tVoltage Value: %d mV\n", raw, mv);

        set_servo_angle(sma_sample(&sma, mv));
        vTaskDelay(pdMS_TO_TICKS(SUPERLOOP_DELAY));
    }
}
