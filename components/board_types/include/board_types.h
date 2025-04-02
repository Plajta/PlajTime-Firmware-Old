#ifndef BOARD_TYPES_H
#define BOARD_TYPES_H

#include "board_button_types.h"

typedef struct {
    button_callback_t button_callback;
    void (*sleep_reset_timer)(void);
    void (*battery_state_callback)(void* battery_state, void* supply_state);
} board_t;

typedef struct {
    char* model_number;
    char* serial_number;
    char* firmware_revision;
    char* hardware_revision;
    char* software_revision;
    char* manufacturer;
} board_desc_t;

extern const board_desc_t board_desc;

#endif
