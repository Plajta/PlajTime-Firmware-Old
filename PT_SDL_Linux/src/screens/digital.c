#include <math.h>
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/time.h>

#include "lvgl.h"
#include "digital.h"
#include "styles.h"

void pt_init_digital(lv_obj_t** pt_screen)
{
    digital = lv_obj_create(NULL);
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

    lv_label_set_text(label_clock, "00:00");
    lv_obj_align(label_clock, LV_ALIGN_CENTER, 0, -10);

    lv_label_set_text(label_date, "0. 0. 0000");
    lv_obj_align(label_date, LV_ALIGN_CENTER, 0, 24);

    lv_obj_set_style_text_font(label_clock, &lv_font_montserrat_48, 0);
    lv_obj_set_style_text_font(label_date, &lv_font_montserrat_26, 0);

    pt_digital_update_time();

    *pt_screen = digital;
}

void pt_digital_update_time(void)
{
    //Get current time - down to the microsecond
    struct timeval now;
    gettimeofday(&now, NULL);
    struct tm *tm_struct = localtime(&now.tv_sec);
    uint8_t time_hour = (tm_struct->tm_hour)%12;
    uint8_t time_min = (tm_struct->tm_min);
    uint8_t time_sec = (tm_struct->tm_sec);

    int year = (tm_struct->tm_year) + 1900;
    uint8_t mon = (tm_struct->tm_mon) + 1;
    uint8_t day = tm_struct->tm_mday;

    char time_string[6];
    sprintf(time_string, "%02d:%02d", time_hour, time_min);

    char date_string[13];
    sprintf(date_string, "%d. %02d. %02d", day, mon, year);

    lv_label_set_text(label_clock, time_string);
    lv_label_set_text(label_date, date_string);
}