#ifndef BOARD_BUTTON_TYPES_H
#define BOARD_BUTTON_TYPES_H

enum {
    BUTTON_STATE_CLICKED,
    BUTTON_STATE_HOLD
};

typedef void (*button_callback_t)(int);

#endif
