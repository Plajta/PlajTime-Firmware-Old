#include "lvgl.h"
#include "math.h"


#define DEG30_IN_RAD (30.0/180.0)*M_PI
#define DEG6_IN_RAD (6.0/180.0)*M_PI

#define DISPLAY_RADIUS 233

//Watchface radiuses
#define OUTER_RADIUS 231
#define INNER_RADIUS OUTER_RADIUS-5
#define NUMBER_RADIUS INNER_RADIUS-40

#define LONG_LINE_FREQ 5
#define LONGER_LINE_FREQ 15
#define THICKER_LINE_FREQ 15

#define SMOOTH_HANDS

static lv_point_precise_t p[60][2];
static lv_point_precise_t hour_points[2];
static lv_point_precise_t min_points[2];
static lv_point_precise_t sec_points[2];

static lv_obj_t * analog_hour;
static lv_obj_t * analog_min;
static lv_obj_t * analog_sec;

static lv_timer_t * analog_timer;

lv_obj_t* pt_watchface_analog(void);
void pt_watchface_analog_update_time(lv_timer_t * timer);
void pt_watchface_analog_remove_timer(lv_event_t * event);
