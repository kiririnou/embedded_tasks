#include "hwl/display_7_segment.h"
#include "gpio.h"

typedef struct
{
    GPIO_TypeDef* port;
    uint16_t top_left;
    uint16_t top_middle;
    uint16_t top_right;
    uint16_t centre_middle;
    uint16_t bottom_left;
    uint16_t bottom_middle;
    uint16_t bottom_right;
} hwl_display_7_segment_t;

// clang-format off
static hwl_display_7_segment_t s_displays[HWL_DISPLAY_7_SEGMENT_INST_MAX] = {
    [HWL_DISPLAY_7_SEGMENT_INST_1] = {
        .port = GPIOA,
        .top_left = GPIO_PIN_7,
        .top_middle = GPIO_PIN_6,
        .top_right = GPIO_PIN_5,
        .centre_middle = GPIO_PIN_15,
        .bottom_left = GPIO_PIN_0,
        .bottom_middle = GPIO_PIN_1,
        .bottom_right = GPIO_PIN_4,
    },
};
// clang-format on

static uint16_t hwl_digit_to_pin_mask(hwl_display_7_segment_inst_t inst, uint8_t digit)
{
    hwl_display_7_segment_t* display = &s_displays[inst];
    uint16_t mask = 0;

    switch (digit) {
    case 0:
        mask = display->top_left | display->top_middle | display->top_right |
               display->bottom_left | display->bottom_middle | display->bottom_right;
        break;
    case 1:
        mask = display->top_right | display->bottom_right;
        break;
    case 2:
        mask = display->top_middle | display->top_right | display->centre_middle |
               display->bottom_left | display->bottom_middle;
        break;
    case 3:
        mask = display->top_middle | display->top_right | display->centre_middle |
               display->bottom_middle | display->bottom_right;
        break;
    case 4:
        mask = display->top_left | display->top_right | display->centre_middle | display->bottom_right;
        break;
    case 5:
        mask = display->top_middle | display->top_left | display->centre_middle |
               display->bottom_right | display->bottom_middle;
        break;
    case 6:
        mask = display->top_middle | display->top_left | display->centre_middle |
               display->bottom_left | display->bottom_middle | display->bottom_right;
        break;
    case 7:
        mask = display->top_middle | display->top_right | display->bottom_right;
        break;
    case 8:
        mask = display->top_left | display->top_middle | display->top_right |
               display->centre_middle |
               display->bottom_left | display->bottom_middle | display->bottom_right;
        break;
    case 9:
        mask = display->top_left | display->top_middle | display->top_right |
               display->centre_middle | display->bottom_right | display->bottom_middle;
        break;
    default:
        mask = 0;
        break;
    }

    return mask;
}

hwl_result_t hwl_display_7_segment_reset(hwl_display_7_segment_inst_t inst)
{
    hwl_result_t rc = HWL_RESULT_OK;

    if (inst >= HWL_DISPLAY_7_SEGMENT_INST_MAX)
    {
        rc = HWL_RESULT_ERROR;
    }

    if (rc == HWL_RESULT_OK)
    {
        // since 8 uses all segments, just use it to turn everything off
        HAL_GPIO_WritePin(s_displays[inst].port, hwl_digit_to_pin_mask(inst, 8), GPIO_PIN_SET);
    }

    return rc;
}

hwl_result_t hwl_display_7_segment_set_digit(hwl_display_7_segment_inst_t inst, uint8_t digit)
{
    hwl_result_t rc = HWL_RESULT_OK;

    if (inst >= HWL_DISPLAY_7_SEGMENT_INST_MAX)
    {
        rc = HWL_RESULT_ERROR;
    }

    if (rc == HWL_RESULT_OK)
    {
        // clear screen
        rc = hwl_display_7_segment_reset(inst);
    }

    if (rc == HWL_RESULT_OK)
    {
        HAL_GPIO_WritePin(s_displays[inst].port, hwl_digit_to_pin_mask(inst, digit), GPIO_PIN_RESET);
    }

    return rc;
}
