#ifndef BOARD_BATTERY_TYPES_H
#define BOARD_BATTERY_TYPES_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint8_t percent;
    uint16_t voltage;
    uint16_t current;
    uint8_t fault_status;
    bool ts_enabled;
} battery_state_t;

typedef struct {
    uint16_t voltage;
    uint16_t current;
    uint8_t charge_status;
    uint8_t bus_status;
} supply_state_t;

#endif /* BOARD_BATTERY_TYPES_H */
