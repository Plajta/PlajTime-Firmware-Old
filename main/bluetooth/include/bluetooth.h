#ifndef BLE_MODULE_H
#define BLE_MODULE_H

#include "esp_err.h"
#define DEVICE_NAME "PlajTime"

esp_err_t ble_init(void);
esp_err_t ble_sleep(void);
esp_err_t ble_wakeup(void);
esp_err_t ble_update_battery_level(uint8_t* level);
esp_err_t ble_deinit(void);

#endif
