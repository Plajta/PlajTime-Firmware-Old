#ifndef BATTERY_H
#define BATTERY_H

#include "esp_timer.h"

#define BATTERY_ASK_PERIOD_MS 5000

void pic_set_board_defaults();
void meassure_battery();
void pic_create_periodic_timer(esp_timer_cb_t battery_meassure_init);

#endif
