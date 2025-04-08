#ifndef GUI_CONTROL
#define GUI_CONTROL

#include "misc/lv_types.h"

#define GUI_CONTROL_N_ROWS 2

static lv_obj_t* gui_control_rows[GUI_CONTROL_N_ROWS];

lv_obj_t* gui_control_init(void);

#endif
