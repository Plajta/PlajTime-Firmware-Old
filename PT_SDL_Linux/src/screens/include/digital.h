#include "lvgl.h"

static lv_obj_t * label_clock;
static lv_obj_t * label_date;

static lv_obj_t * label_battery;   // Added Battery and USB stats labes
static lv_obj_t * label_pbus;      // Added Battery and USB stats labes

static lv_timer_t * digital_timer;

static char time_string[6];
static char date_string[13];

static char batt_stat[7+1+7+1+7];  // Added Battery and USB stats labes
static char pbus_stat[3+1+7+1+7];  // Added Battery and USB stats labes

lv_obj_t* pt_watchface_digital(void);
void pt_watchface_digital_update_time(void);
void pt_watchface_digital_tick(lv_timer_t * timer);
void pt_watchface_digital_remove_timer(lv_event_t * event);
