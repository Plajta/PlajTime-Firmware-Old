#include "../../../lvgl/lvgl.h"

enum Screens {
    BOOT_SPLASH = 0,
    WATCHFACE,
    DIGITAL,
    NUM_RESOURCES // Add menus before this one
};

extern lv_obj_t *pt_screens[NUM_RESOURCES];

void pt_init_menus(void);
void pt_splash(void);
void pt_update_time(void);
