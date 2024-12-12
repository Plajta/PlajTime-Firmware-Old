#ifndef PT_GUI
#define PT_GUI

#include "freertos/idf_additions.h"
#include "misc/lv_style.h"

#define PERIOD_MS 2
#define LVGL_TASK_STACK_SIZE (4 * 1024)
#define LVGL_TASK_PRIORITY 2
#define LVGL_TASK_MAX_DELAY 500

extern lv_style_t watchface_base;

static SemaphoreHandle_t gui_mux = NULL;

void gui_init(void);
#endif
