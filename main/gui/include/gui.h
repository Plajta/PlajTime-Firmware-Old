#ifndef PT_GUI
#define PT_GUI

#include <src/display/lv_display.h>
#include "freertos/idf_additions.h"
#include "misc/lv_style.h"
#include "esp_timer.h"

LV_FONT_DECLARE(azeret_mono_132)
LV_FONT_DECLARE(azeret_mono_48)
LV_FONT_DECLARE(azeret_mono_30)
// Icons are in plajtime_icons.h

typedef lv_obj_t* (*gui_screen_cb_t)(void);

// LVGL setup

#define PERIOD_MS 2
#define LVGL_TASK_STACK_SIZE (4 * 1024)
#define LVGL_TASK_PRIORITY 2
#define LVGL_TASK_MAX_DELAY 33

// Screen layout

#define SCREENS_WIDTH 2
#define SCREENS_HEIGHT 2

#define SETTINGS_SCREEN_X 0 // ALSO USED BY FLASHLIGHT
#define SETTINGS_SCREEN_Y 0 // ALSO USED BY FLASHLIGHT

#define DEFAULT_SCREEN_X 0
#define DEFAULT_SCREEN_Y 1

extern gui_screen_cb_t gui_screens[SCREENS_WIDTH][SCREENS_HEIGHT];

// Style setup

extern lv_style_t watchface_base;

void gui_screen_transition(uint8_t new_x, uint8_t new_y, lv_screen_load_anim_t anim);
void gui_start_timers(void);
void gui_stop_timers(void);
void gui_init(void);
#endif
