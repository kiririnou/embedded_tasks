#include "utils/heartbeat.h"
#include "config.h"
#include "hwl/led.h"
#include "hwl/utils.h"

typedef struct
{
    hwl_led_inst_t inst;
    uint32_t half_period_ms;
    uint32_t last_update_timestamp_ms;
} heartbeat_t;

static heartbeat_t s_heartbeat = {
    .inst = HWL_LED_INST_HEARTBEAT,
    .half_period_ms = CONFIG_LED_HEARTBEAT_HALF_PERIOD_MS,
    .last_update_timestamp_ms = 0u,
};

void heartbeat_led(void)
{
    const uint32_t now = hwl_get_tick();
    if ((uint32_t)(now - s_heartbeat.last_update_timestamp_ms) >= s_heartbeat.half_period_ms)
    {
        hwl_led_toggle(s_heartbeat.inst);
        s_heartbeat.last_update_timestamp_ms = now;
    }
}
