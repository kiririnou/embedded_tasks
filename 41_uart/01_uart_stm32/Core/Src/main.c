/* USER CODE BEGIN Header */
/**
 *******************2***********************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "gpio.h"
#include "usart.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "gpio.h"
#include "stm32f4xx_hal_gpio.h"
#include "stm32f4xx_hal_uart.h"
#include "usart.h"
#include "utils/log.h"
#include <string.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

#define MSG_SEND_HALF_PERIOD 1000u

typedef enum __attribute__((__packed__))
{
    CMD_LED_SET_STATE = 0x01,
} command_t;

typedef enum __attribute__((__packed__))
{
    LED_ON = 0x01,
    LED_OFF = 0x02,
} led_state_t;

#define PACKET_MAGIC (0xABCD)
typedef struct
{
    uint16_t magic;
    command_t cmd;
    uint8_t data;
    uint16_t crc;
} packet_t;

static uint16_t crc16_modbus(const uint8_t* data, size_t len)
{
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < len; ++i)
    {
        crc ^= data[i];
        for (size_t bit = 0; bit < 8; ++bit)
        {
            if (crc & 1)
                crc = (uint16_t)((crc >> 1) ^ 0xA001);
            else
                crc >>= 1;
        }
    }

    return crc;
}

static void packet_calc_crc(packet_t* packet)
{
    packet->crc = crc16_modbus((const uint8_t*)packet, offsetof(packet_t, crc));
}

static uint8_t packet_check_crc(packet_t* packet)
{
    uint16_t crc = crc16_modbus((uint8_t*)packet, offsetof(packet_t, crc));
    return packet->crc == crc;
}

static void led_set_state(uint8_t state)
{
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, state == LED_ON ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

static uint32_t now = 0u;
static uint32_t last_msg_send_ms = 0u;

static volatile uint8_t s_uart_rx_data;
static volatile uint8_t s_uart_rx_buffer[sizeof(packet_t)] = {0};
static volatile uint8_t s_uart_rx_idx = 0u;
static volatile uint8_t s_packet_ready = 0u;
static packet_t* pkt_rx = (packet_t*)s_uart_rx_buffer;

void HAL_UART_RxCpltCallback(UART_HandleTypeDef* huart)
{
    if (huart == &huart1)
    {
        // accept new data only when previous packet was processed
        if (s_packet_ready == 0u)
        {
            s_uart_rx_buffer[s_uart_rx_idx++] = s_uart_rx_data;

            if (s_uart_rx_idx == 6)
            {
                if (s_uart_rx_buffer[0] == 0xCD && s_uart_rx_buffer[1] == 0xAB)
                {
                    s_packet_ready = 1u;
                }
            }
            s_uart_rx_idx %= sizeof(s_uart_rx_buffer);
        }

        HAL_UART_Receive_IT(&huart1, &s_uart_rx_data, 1);
    }
}
/* USER CODE END 0 */

/**
 * @brief  The application entry point.
 * @retval int
 */
int main(void)
{

    /* USER CODE BEGIN 1 */

    /* USER CODE END 1 */

    /* MCU Configuration--------------------------------------------------------*/

    /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
    HAL_Init();

    /* USER CODE BEGIN Init */

    /* USER CODE END Init */

    /* Configure the system clock */
    SystemClock_Config();

    /* USER CODE BEGIN SysInit */

    /* USER CODE END SysInit */

    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_USART1_UART_Init();
    MX_USART2_UART_Init();
    /* USER CODE BEGIN 2 */
    packet_t pkt_tx = {
        .magic = PACKET_MAGIC,
        .cmd = CMD_LED_SET_STATE,
        .data = LED_OFF,
        .crc = 0u,
    };

    led_set_state(0u);

    LOG_INFO("Board started...");

    HAL_UART_Receive_IT(&huart1, &s_uart_rx_data, 1);
    /* USER CODE END 2 */

    /* Infinite loop */
    /* USER CODE BEGIN WHILE */
    while (1)
    {
        now = HAL_GetTick();

        if ((uint32_t)(now - last_msg_send_ms) >= MSG_SEND_HALF_PERIOD)
        {
            last_msg_send_ms = now;

            pkt_tx.data = pkt_tx.data == LED_OFF ? LED_ON : LED_OFF;
            packet_calc_crc(&pkt_tx);
            HAL_UART_Transmit(&huart1, (const uint8_t*)&pkt_tx, sizeof(packet_t), 100);
            LOG_INFO("sent data: [magic: %04x | cmd: %02x | data: %02x | crc: %04x]",
                     pkt_tx.magic,
                     pkt_tx.cmd,
                     pkt_tx.data,
                     pkt_tx.crc);
        }

        if (s_packet_ready == 1u)
        {
            LOG_INFO("received data: [magic: %04x | cmd: %02x | data: %02x | crc: %04x]",
                        pkt_rx->magic, pkt_rx->cmd, pkt_rx->data, pkt_rx->crc);
            if (packet_check_crc(pkt_rx))
            {
                led_set_state(pkt_rx->data == LED_ON);
            }
            else
            {
                uint16_t crc = crc16_modbus((uint8_t*)pkt_rx, offsetof(packet_t, crc));
                LOG_ERROR("pkt_rx: crc check failed: %04x != %04x", pkt_rx->crc, crc);
            }
            s_packet_ready = 0u;
            memset(s_uart_rx_buffer, 0, sizeof(s_uart_rx_buffer));
        }
        /* USER CODE END WHILE */

        /* USER CODE BEGIN 3 */
    }
    /* USER CODE END 3 */
}

/**
 * @brief System Clock Configuration
 * @retval None
 */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    /** Configure the main internal regulator output voltage
     */
    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

    /** Initializes the RCC Oscillators according to the specified parameters
     * in the RCC_OscInitTypeDef structure.
     */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    /** Initializes the CPU, AHB and APB buses clocks
     */
    RCC_ClkInitStruct.ClockType =
        RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
    {
        Error_Handler();
    }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
 * @brief  This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler(void)
{
    /* USER CODE BEGIN Error_Handler_Debug */
    /* User can add his own implementation to report the HAL error return state */
    __disable_irq();
    while (1)
    {
    }
    /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
 * @brief  Reports the name of the source file and the source line number
 *         where the assert_param error has occurred.
 * @param  file: pointer to the source file name
 * @param  line: assert_param error line source number
 * @retval None
 */
void assert_failed(uint8_t* file, uint32_t line)
{
    /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line number,
       printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
    /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
