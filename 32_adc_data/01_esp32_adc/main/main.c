/*
 * SPDX-FileCopyrightText: 2010-2026 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <math.h>
#include <stdio.h>
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_cali_scheme.h"
#include "esp_err.h"
#include "hal/adc_types.h"
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/task.h"
#include "portmacro.h"
#include "esp_adc/adc_oneshot.h"

#define V_REF 1100
#define ADC_RESOLUTION 4096

static adc_oneshot_unit_handle_t adc1_handle;

static adc_oneshot_unit_init_cfg_t adc1_cfg = {
    .unit_id = ADC_UNIT_1,
    .ulp_mode = ADC_ULP_MODE_DISABLE,
};

static adc_oneshot_chan_cfg_t adc1_chan_cfg = {
    .bitwidth = ADC_BITWIDTH_12,
    .atten = ADC_ATTEN_DB_12,
};

static adc_cali_handle_t cali_handle;

static adc_cali_curve_fitting_config_t cali_config = {
    .unit_id = ADC_UNIT_1,
    .chan = ADC_CHANNEL_0,
    .atten = ADC_ATTEN_DB_0,
    .bitwidth = ADC_BITWIDTH_12,
};

void app_main(void)
{
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&adc1_cfg, &adc1_handle));
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, ADC_CHANNEL_0, &adc1_chan_cfg));
    ESP_ERROR_CHECK(adc_cali_create_scheme_curve_fitting(&cali_config, &cali_handle));

    const TickType_t interval = pdMS_TO_TICKS(500);
    TickType_t last_update = xTaskGetTickCount();
    while (1)
    {
        int raw = 0;
        ESP_ERROR_CHECK(adc_oneshot_read(adc1_handle, ADC_CHANNEL_0, &raw));
        int cali_voltage = 0;
        ESP_ERROR_CHECK(adc_cali_raw_to_voltage(cali_handle, raw, &cali_voltage));
        const int calc_voltage = (int)((raw * V_REF) / ADC_RESOLUTION);
        const float obs_error = ((float)abs(calc_voltage - cali_voltage) / cali_voltage) * 100.0f;

        printf("raw: %d | cali_voltage: %d | calc_voltage: %d | obs_error: %.2f%%\n", raw, cali_voltage, calc_voltage, obs_error);
        fflush(stdout);

        xTaskDelayUntil(&last_update, interval);
    }
}
