#include "../../lvgl/lvgl.h"

#define DEG30_IN_RAD (30.0/180.0)*M_PI
#define DEG6_IN_RAD (6.0/180.0)*M_PI

#define DISPLAY_RADIUS 233

//Watchface radiuses
#define OUTER_RADIUS 231
#define INNER_RADIUS OUTER_RADIUS-5

#define NUM_OF_LINES 60

#define LONG_LINE_FREQ 5
#define LONGER_LINE_FREQ 15
#define THICKER_LINE_FREQ 15

static lv_point_precise_t p[NUM_OF_LINES][2];

void pt_init_watchface(lv_obj_t** pt_screen);
