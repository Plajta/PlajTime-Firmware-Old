#ifndef GATT_SVR_H
#define GATT_SVR_H

#include "esp_err.h"
#include <stdint.h>
#define SECONDS_FRACTIONS_TO_US(fractions) ((fractions) * 1000000 / 256)



int gatt_svc_init(void);
void on_subscribe_gatt_cb(uint16_t attr_handle, uint8_t cur_notify);
esp_err_t send_battery_level_notification(uint16_t conn_handle, uint8_t * level);
#endif
