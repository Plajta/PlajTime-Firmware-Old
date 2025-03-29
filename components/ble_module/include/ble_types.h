#ifndef BLE_TYPES_H
#define BLE_TYPES_H

#include <stdint.h>

typedef struct {
    uint8_t percentage;
} ble_batt_t;

extern ble_batt_t ble_batt;

#endif
