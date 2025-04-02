#ifndef BOARD_BATTERY_TYPES_H
#define BOARD_BATTERY_TYPES_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint8_t percent;
    uint8_t voltage;
    uint8_t current;
    uint8_t fault_status;
    uint8_t ts_enabled;
} battery_state_t;

typedef struct {
    uint8_t voltage;
    uint8_t current;
    uint8_t charge_status;
    uint8_t bus_status;
} supply_state_t;

#endif /* BOARD_BATTERY_TYPES_H */
