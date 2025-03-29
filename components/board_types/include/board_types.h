#ifndef BOARD_TYPES_H
#define BOARD_TYPES_H

#include "board_button_types.h"

typedef struct {
    button_callback_t button_callback;
    void (*sleep_reset_timer)(void);
} board_t;

#endif
