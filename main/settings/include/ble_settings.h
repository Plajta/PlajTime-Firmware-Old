#ifndef BLE_SETTINGS_H
#define BLE_SETTINGS_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
  uint8_t enabled;
} ble_settings_t;

void set_ble_default_settings(void);
bool is_ble_settings_valid(void);
void open_ble_settings(void);
void close_ble_settings(void);
void set_ble_settings(const ble_settings_t *settings);
void get_ble_settings(ble_settings_t *settings);
void commit_ble_settings(void);

#endif
