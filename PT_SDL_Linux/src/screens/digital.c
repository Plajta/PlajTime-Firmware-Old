#include <src/core/lv_obj_pos.h>
#include <src/misc/lv_types.h>
#include <src/widgets/label/lv_label.h>
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/time.h>

#include "lvgl.h"
#include "digital.h"
#include "styles.h"

lv_obj_t* pt_watchface_digital(void)
{
    lv_obj_t * digital = lv_obj_create(NULL);
    lv_obj_set_size(digital, 466, 466);
    lv_obj_center(digital);
    lv_obj_set_scrollbar_mode(digital, LV_SCROLLBAR_MODE_OFF);
    lv_obj_add_style(digital, &watchface_base, 0);
    lv_obj_set_style_bg_grad(digital, &watchface_grad, 0);

    lv_obj_t * digital_mask = lv_obj_create(digital);
    lv_obj_set_size(digital_mask, 350, 350);
    lv_obj_center(digital_mask);
    lv_obj_add_style(digital_mask, &watchface_base, 0);

    lv_obj_t * digital_mask2 = lv_obj_create(digital);
    lv_obj_set_size(digital_mask2, 466, 466);
    lv_obj_center(digital_mask2);
    lv_obj_remove_flag(digital_mask2, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_style(digital_mask2, &watchface_base, 0);
    lv_obj_set_style_bg_opa(digital_mask2, LV_OPA_20, 0);

    // create label
    label_clock = lv_label_create(digital);
    label_date = lv_label_create(digital);
    label_battery = lv_label_create(digital);                             // Added Battery and USB stats labes
    label_pbus = lv_label_create(digital);                                // Added Battery and USB stats labes

    pt_watchface_digital_update_time();

    lv_label_set_text_static(label_clock, time_string);
    lv_obj_align(label_clock, LV_ALIGN_CENTER, 0, -10);

    lv_label_set_text(label_date, date_string);
    lv_obj_align(label_date, LV_ALIGN_CENTER, 0, 24);

    lv_label_set_text(label_battery, batt_stat);                          // Added Battery and USB stats labes
    lv_obj_align(label_battery, LV_ALIGN_CENTER, -60, -100);              // Added Battery and USB stats labes

    lv_label_set_text(label_pbus, pbus_stat);                             // Added Battery and USB stats labes
    lv_obj_align(label_pbus, LV_ALIGN_CENTER, 60, -100);                  // Added Battery and USB stats labes

    lv_obj_set_style_text_font(label_clock, &lv_font_montserrat_48, 0);
    lv_obj_set_style_text_font(label_date, &lv_font_montserrat_26, 0);

    lv_obj_set_style_text_font(label_battery, &lv_font_montserrat_14, 0);  // Added Battery and USB stats labes
    lv_obj_set_style_text_font(label_pbus, &lv_font_montserrat_14, 0);     // Added Battery and USB stats labes

    digital_timer = lv_timer_create(pt_watchface_digital_tick, 100, NULL);
    lv_obj_add_event_cb(digital, pt_watchface_digital_remove_timer, LV_EVENT_DELETE, NULL);

    return digital;
}

void pt_watchface_digital_tick(lv_timer_t * timer){
    pt_watchface_digital_update_time();
}

void pt_watchface_digital_update_time(void)
{
    //Get current time - down to the microsecond
    struct timeval now;
    gettimeofday(&now, NULL);
    struct tm *tm_struct = localtime(&now.tv_sec);
    uint8_t time_hour = (tm_struct->tm_hour);
    uint8_t time_min = (tm_struct->tm_min);
    uint8_t time_sec = (tm_struct->tm_sec);

    int year = (tm_struct->tm_year) + 1900;
    uint8_t mon = (tm_struct->tm_mon) + 1;
    uint8_t day = tm_struct->tm_mday;

    sprintf(time_string, "%02d:%02d", time_hour, time_min);

    sprintf(date_string, "%d. %02d. %02d", day, mon, year);

    sprintf(batt_stat, "Battery\n%4d mV\n%4d mA", 4128, -35);              // Added Battery and USB stats labes
    sprintf(pbus_stat, "USB\n%4d mV\n%4d mA", 4600, 120);                  // Added Battery and USB stats labes

    lv_obj_invalidate(label_clock);
    lv_obj_invalidate(label_date);

    lv_obj_invalidate(label_battery);                                      // Added Battery and USB stats labes
    lv_obj_invalidate(label_pbus);                                         // Added Battery and USB stats labes
}

void pt_watchface_digital_remove_timer(lv_event_t * event){
    lv_timer_delete(digital_timer);
}
