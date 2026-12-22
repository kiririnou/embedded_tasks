#ifndef DISPLAY_H_
#define DISPLAY_H_

#include "common.h"
#include <stdint.h>

typedef enum
{
    DISPLAY_POSITION_1 = 0u,
    DISPLAY_POSITION_2,
    DISPLAY_POSITION_3,
    DISPLAY_POSITION_4,
    DISPLAY_POSITION_MAX,
} display_position_t;

NO_DISCARD result_t display_init(void);
NO_DISCARD result_t display_set_position(display_position_t pos, uint8_t state);
NO_DISCARD result_t display_reset_position(void);
NO_DISCARD result_t display_toggle_position(display_position_t pos);
NO_DISCARD result_t display_blink_position(display_position_t pos);

NO_DISCARD result_t display_show_digit(uint8_t digit);
NO_DISCARD result_t display_reset_digit(void);

#endif /* DISPLAY_H_ */
