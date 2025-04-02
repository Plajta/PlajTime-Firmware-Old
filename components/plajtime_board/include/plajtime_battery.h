#ifndef BATTERY_H
#define BATTERY_H

#include "board_battery_types.h"
#include "esp_timer.h"

#define BATTERY_ASK_PERIOD_MS CONFIG_BATTERY_ASK_PERIOD_MS
#define TS_INSTALLED CONFIG_TS_INSTALLED

void pic_set_board_defaults();
void measure_battery(void* cb);
void pic_create_periodic_timer(esp_timer_cb_t battery_measure_init, void * cb);

void get_battery_state(battery_state_t* state);

void get_supply_state(supply_state_t* state);

static uint16_t vbus;
static int16_t ibus;
static uint16_t vbat;
static int16_t ibat;

static bool bat_dead;

#endif
