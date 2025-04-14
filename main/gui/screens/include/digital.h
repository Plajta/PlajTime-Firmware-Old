#ifndef WATCHFACE_DIGITAL
#define WATCHFACE_DIGITAL

#include "misc/lv_types.h"

#define DIGITAL_WATCHFACE_UPDATE_RATE_MS 250

extern lv_obj_t * digital;

static lv_obj_t * label_hour;
static lv_obj_t * label_minute;
static lv_obj_t * label_second;

static lv_obj_t * label_date;

static lv_obj_t * label_battery;
static lv_obj_t * label_charging_indicator;


static lv_timer_t * digital_timer;


static uint8_t last_hour;
static uint8_t last_minute;
static uint8_t last_second;

static uint8_t last_yday;

static uint8_t last_battery_index;
static bool last_charging;

lv_obj_t* watchface_digital_init(void);
void watchface_digital_remove_timer(lv_event_t * event);
#endif
