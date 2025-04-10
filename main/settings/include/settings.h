#ifndef SETTINGS_H
#define SETTINGS_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
  uint8_t enabled;
} ble_settings_t;

typedef struct {
  ble_settings_t* ble;
} settings_t;

void set_default_settings(void);
bool is_settings_valid(void);
void open_settings(void);
void close_settings(void);
void set_settings(const settings_t *settings);
void get_settings(settings_t *settings);
void commit_settings(void);

#endif
