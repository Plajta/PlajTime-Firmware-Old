#ifndef SETTINGS_H
#define SETTINGS_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
  uint8_t enabled;
} ble_settings_t;

void set_default_settings();
bool is_settings_valid();
void set_ble_settings(const ble_settings_t *settings);
void get_ble_settings(ble_settings_t *settings);

#endif
