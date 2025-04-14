#ifndef WATCHFACE_DIGITAL
#define WATCHFACE_DIGITAL

#include "misc/lv_types.h"

#define DIGITAL_WATCHFACE_UPDATE_RATE_MS 250

extern lv_obj_t * digital;

lv_obj_t* watchface_digital_init(void);
void watchface_digital_remove_timer(lv_event_t * event);
#endif
