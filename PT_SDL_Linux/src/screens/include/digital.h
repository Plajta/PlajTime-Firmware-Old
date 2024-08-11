#include "lvgl.h"

static lv_obj_t * label_clock;
static lv_obj_t * label_date;

static lv_timer_t * digital_timer;

static char time_string[6];
static char date_string[13];

lv_obj_t* pt_watchface_digital(void);
void pt_watchface_digital_update_time(void);
void pt_watchface_digital_tick(lv_timer_t * timer);
void pt_watchface_digital_remove_timer(lv_event_t * event);
