#include "lvgl.h"

void pt_init_digital(lv_obj_t** pt_screen);
void pt_digital_update_time(void);

static lv_obj_t * digital;
static lv_obj_t * label_clock;
static lv_obj_t * label_date;