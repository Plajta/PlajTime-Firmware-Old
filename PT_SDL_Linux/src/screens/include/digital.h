#include "../../../lvgl/lvgl.h"

#define DISPLAY_RADIUS 233

//Watchface radiuses
#define OUTER_RADIUS 231
#define INNER_RADIUS OUTER_RADIUS-5

void pt_init_digital(lv_obj_t** pt_screen);
void pt_digital_update_time(void);

static lv_obj_t * digital;
static lv_obj_t * label;