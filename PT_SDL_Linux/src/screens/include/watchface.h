#include "../../../lvgl/lvgl.h"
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

static lv_obj_t * watchface_hour;
static lv_obj_t * watchface_min;
static lv_obj_t * watchface_sec;

void pt_init_watchface(lv_obj_t** pt_screen);
void pt_watchface_update_time(void);
