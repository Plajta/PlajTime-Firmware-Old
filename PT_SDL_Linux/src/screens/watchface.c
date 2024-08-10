#include <math.h>
#include <time.h>
#include <stdlib.h>
#include <sys/time.h>
#include <stdio.h>

#include "../../lvgl/lvgl.h"
#include "include/watchface.h"
#include "../styles/include/styles.h"

void pt_init_watchface(lv_obj_t** pt_screen)
{
    //Background
    lv_obj_t * watchface = lv_obj_create(NULL);
    lv_obj_set_size(watchface, 466, 466);
    lv_obj_center(watchface);
    lv_obj_remove_flag(watchface, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scrollbar_mode(watchface, LV_SCROLLBAR_MODE_OFF);
    lv_obj_add_style(watchface, &watchface_base, 0);
    lv_obj_set_style_bg_grad(watchface, &watchface_grad, 0);

    //Mask over gradient
    lv_obj_t * watchface_mask = lv_obj_create(watchface);
    lv_obj_set_size(watchface_mask, 350, 350);
    lv_obj_center(watchface_mask);
    lv_obj_add_style(watchface_mask, &watchface_base, 0);

    //Gray layer with all the watch stuff on it
    lv_obj_t * watchface_mask2 = lv_obj_create(watchface);
    lv_obj_set_size(watchface_mask2, 466, 466);
    lv_obj_center(watchface_mask2);
    lv_obj_add_style(watchface_mask2, &watchface_base, 0);
    lv_obj_set_style_bg_opa(watchface_mask2, LV_OPA_20, 0);

    //Minute line placement
    uint8_t i;
    for(i = 0; i < 60; i++) {
        lv_obj_t * line = lv_line_create(watchface_mask2);

        //Every THICKER_LINE_FREQ-th line make a different shade
        uint8_t shade = i%THICKER_LINE_FREQ==0 ? 3 : 1;
        lv_obj_set_style_line_color(line, lv_palette_darken(LV_PALETTE_GREY, shade), 0);

        //Every THICKER_LINE_FREQ-th line make a different thickness
        uint8_t width = i%THICKER_LINE_FREQ==0 ? 3 : 2;
        lv_obj_set_style_line_width(line, width, 0);

        //Every LONG_LINE_FREQ-th and LONGER_LINE_FREQ-th line make a different length
        uint8_t inner_mod = i%LONG_LINE_FREQ==0 ? 7 : 0;
        inner_mod += i%LONGER_LINE_FREQ==0 ? 5 : 0;

        float angle = DEG6_IN_RAD*i;

        p[i][0].x=(int32_t)(OUTER_RADIUS*cos(angle))+DISPLAY_RADIUS;
        p[i][0].y=(int32_t)(OUTER_RADIUS*sin(angle))+DISPLAY_RADIUS;
        p[i][1].x=(int32_t)((INNER_RADIUS-inner_mod)*cos(angle))+DISPLAY_RADIUS;
        p[i][1].y=(int32_t)((INNER_RADIUS-inner_mod)*sin(angle))+DISPLAY_RADIUS;

        lv_line_set_points(line, p[i], 2);
    }

    //Number placement
    for(i = 1; i <= 12; i++) {
        lv_obj_t * number = lv_label_create(watchface_mask2);
        lv_label_set_text_fmt(number, "%d", i);
        lv_obj_set_style_text_align(number, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_set_style_text_font(number, &lv_font_montserrat_48, 0);
        lv_obj_set_style_text_color(number, lv_palette_main(LV_PALETTE_GREY), 0);

        float angle = (DEG30_IN_RAD*i)-(3*DEG30_IN_RAD);
        int x = (int)((NUMBER_RADIUS)*cos(angle));
        int y = (int)((NUMBER_RADIUS)*sin(angle));
        lv_obj_align(number, LV_ALIGN_CENTER, x, y);
    }

    //Hour hand
    watchface_hour = lv_line_create(watchface_mask2);
    lv_obj_set_style_line_color(watchface_hour, lv_palette_darken(LV_PALETTE_RED, 4), 0);
    lv_obj_set_style_line_width(watchface_hour, 4, 0);
    lv_obj_set_style_line_rounded(watchface_hour, true, 0);
    lv_line_set_points_mutable(watchface_hour, hour_points, 2);
    lv_obj_set_size(watchface_hour, 466, 466);

    //Minute hand
    watchface_min = lv_line_create(watchface_mask2);
    lv_obj_set_style_line_color(watchface_min, lv_palette_darken(LV_PALETTE_GREY, 1), 0);
    lv_obj_set_style_line_width(watchface_min, 3, 0);
    lv_obj_set_style_line_rounded(watchface_min, true, 0);
    lv_line_set_points_mutable(watchface_min, min_points, 2);
    lv_obj_set_size(watchface_min, 466, 466);

    //Second hand
    watchface_sec = lv_line_create(watchface_mask2);
    lv_obj_set_style_line_color(watchface_sec, lv_palette_darken(LV_PALETTE_ORANGE, 1), 0);
    lv_obj_set_style_line_width(watchface_sec, 2, 0);
    lv_obj_set_style_line_rounded(watchface_sec, true, 0);
    lv_line_set_points_mutable(watchface_sec, sec_points, 2);
    lv_obj_set_size(watchface_sec, 466, 466);

    //Axis - that small white circle in the middle
    lv_obj_t * watchface_axis = lv_obj_create(watchface_mask2);
    lv_obj_set_size(watchface_axis, 15, 15);
    lv_obj_center(watchface_axis);
    lv_obj_add_style(watchface_axis, &watchface_base, 0);
    lv_obj_set_style_bg_color(watchface_axis, lv_color_white(), 0);

    pt_watchface_update_time();

    *pt_screen = watchface;
}

void pt_watchface_update_time(void)
{
    //Get current time - down to the microsecond
    struct timeval now;
    gettimeofday(&now, NULL);
    struct tm *tm_struct = localtime(&now.tv_sec);
    uint8_t time_hour = (tm_struct->tm_hour)%12;
    uint8_t time_min = (tm_struct->tm_min);
    uint8_t time_sec = (tm_struct->tm_sec);

    //Calculate hand angle
    #ifdef SMOOTH_HANDS
        float angle_hour = (DEG30_IN_RAD*time_hour)-(3*DEG30_IN_RAD)+(DEG6_IN_RAD*(time_min/12.));
        float angle_minute = (DEG6_IN_RAD*time_min)-(3*DEG30_IN_RAD)+(DEG6_IN_RAD*(time_sec/60.));
        float angle_sec = (DEG6_IN_RAD*time_sec)-(3*DEG30_IN_RAD)+(DEG6_IN_RAD*(now.tv_usec/1000000.));
    #else
        float angle_hour = (DEG30_IN_RAD*time_hour)-(3*DEG30_IN_RAD);
        float angle_minute = (DEG6_IN_RAD*time_min)-(3*DEG30_IN_RAD);
        float angle_sec = (DEG6_IN_RAD*time_sec)-(3*DEG30_IN_RAD);
    #endif

    //Calculate ending points of hound, minute and second hands
    hour_points[0].x = DISPLAY_RADIUS;
    hour_points[0].y = DISPLAY_RADIUS;
    hour_points[1].x = (int32_t)(INNER_RADIUS-80)*cos(angle_hour)+DISPLAY_RADIUS;
    hour_points[1].y = (int32_t)(INNER_RADIUS-80)*sin(angle_hour)+DISPLAY_RADIUS;

    min_points[0].x = DISPLAY_RADIUS;
    min_points[0].y = DISPLAY_RADIUS;
    min_points[1].x = (int32_t)(INNER_RADIUS-30)*cos(angle_minute)+DISPLAY_RADIUS;
    min_points[1].y = (int32_t)(INNER_RADIUS-30)*sin(angle_minute)+DISPLAY_RADIUS;

    sec_points[0].x = DISPLAY_RADIUS;
    sec_points[0].y = DISPLAY_RADIUS;
    sec_points[1].x = (int32_t)(INNER_RADIUS-40)*cos(angle_sec)+DISPLAY_RADIUS;
    sec_points[1].y = (int32_t)(INNER_RADIUS-40)*sin(angle_sec)+DISPLAY_RADIUS;

    //Refresh hands
    lv_obj_invalidate(watchface_hour);
    lv_obj_invalidate(watchface_min);
    lv_obj_invalidate(watchface_sec);
}
