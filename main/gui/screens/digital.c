#include "digital.h"
#include "board_battery_types.h"
#include "core/lv_obj.h"
#include "core/lv_obj_style.h"
#include "core/lv_obj_style_gen.h"
#include "gui.h"
#include "layouts/flex/lv_flex.h"
#include "misc/lv_area.h"
#include "misc/lv_palette.h"
#include "plajtime_battery.h"
#include "widgets/label/lv_label.h"
#include <sys/_intsup.h>
#include <sys/time.h>
#include "board.h"
#include "plajtime_icons.h"

static lv_obj_t * label_hour;
static lv_obj_t * label_minute;
static lv_obj_t * label_second;

static lv_obj_t * label_date;

static lv_obj_t * label_battery;
static lv_obj_t * label_charging_indicator;


static lv_timer_t * digital_timer;

static uint8_t last_hour;
static uint8_t last_minute;
static uint8_t last_second;

static uint8_t last_yday;

static uint8_t last_battery_index;
static bool last_charging;

void watchface_digital_update_time(bool optimized);
void watchface_digital_check_update_battery(bool optimized);
void watchface_digital_tick(lv_timer_t * timer);

lv_obj_t* watchface_digital_init(void)
{
    lv_obj_t* digital = lv_obj_create(NULL);
    lv_obj_set_size(digital, 466, 466);
    lv_obj_center(digital);
    lv_obj_remove_flag(digital, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scrollbar_mode(digital, LV_SCROLLBAR_MODE_OFF);
    lv_obj_add_style(digital, &watchface_base, LV_PART_MAIN);

    /*
        I honestly have no idea why this has to be here except for the fact
        that everything breaks when i remove it.
    */
    lv_obj_t* clock = lv_obj_create(digital);
    lv_obj_remove_style_all(clock);
    lv_obj_set_size(clock, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_center(clock);
    lv_obj_set_style_bg_opa(clock, LV_OPA_TRANSP, 0); // Transparent background
    lv_obj_set_style_border_width(clock, 0, LV_PART_MAIN);

    lv_obj_t* clock_main = lv_obj_create(clock);
    lv_obj_remove_style_all(clock_main);
    lv_obj_set_size(clock_main, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_style_pad_gap(clock_main, 20, LV_PART_MAIN);
    lv_obj_set_flex_flow(clock_main, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(clock_main, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_bg_opa(clock_main, LV_OPA_TRANSP, 0); // Transparent background
    lv_obj_set_style_border_width(clock_main, 0, LV_PART_MAIN);
    lv_obj_align_to(clock_main, digital, LV_ALIGN_CENTER, 0, 0);

    // create label
    label_hour = lv_label_create(clock_main);
    lv_obj_set_style_text_font(label_hour, &azeret_mono_132, 0);
    lv_obj_set_style_text_color(label_hour, lv_palette_lighten(LV_PALETTE_GREY, 1), 0);

    label_minute = lv_label_create(clock_main);
    lv_obj_set_style_text_font(label_minute, &azeret_mono_132, 0);
    lv_obj_set_style_text_color(label_minute, lv_palette_lighten(LV_PALETTE_GREY, 1), 0);

    label_second = lv_label_create(digital);
    lv_obj_set_style_text_font(label_second, &azeret_mono_48, 0);
    lv_obj_set_style_text_color(label_second, lv_palette_lighten(LV_PALETTE_GREY, 1), 0);
    lv_obj_align_to(label_second, clock_main, LV_ALIGN_OUT_RIGHT_MID, -10, 0);

    label_date = lv_label_create(digital);
    lv_label_set_text(label_date, "00.00.00"); // It doesn't align itself properly when this isn't here
    lv_obj_set_style_text_font(label_date, &azeret_mono_30, 0);
    lv_obj_set_style_text_color(label_date, lv_palette_lighten(LV_PALETTE_GREY, 1), 0);
    lv_obj_align_to(label_date, clock_main, LV_ALIGN_OUT_BOTTOM_MID, 0, 10);

    label_battery = lv_label_create(digital);
    lv_obj_remove_style_all(label_battery);
    lv_label_set_text(label_battery, PLAJTIME_BATTERY_EMPTY); // It doesn't align itself properly when this isn't here
    lv_obj_set_style_text_font(label_battery, &plajtime_icons, 0);
    lv_obj_set_style_text_color(label_battery, lv_palette_lighten(LV_PALETTE_GREY, 1), 0);
    lv_obj_align_to(label_battery, clock_main, LV_ALIGN_OUT_LEFT_MID, 10, 0);

    // This is separate because right to left text alignment doesn't work
    label_charging_indicator = lv_label_create(digital);
    lv_obj_remove_style_all(label_charging_indicator);
    lv_label_set_text(label_battery, PLAJTIME_CHARGING); // It doesn't align itself properly when this isn't here
    lv_obj_set_style_text_font(label_charging_indicator, &plajtime_icons, 0);
    lv_obj_set_style_text_color(label_charging_indicator, lv_palette_lighten(LV_PALETTE_GREY, 1), 0);
    lv_obj_align_to(label_charging_indicator, label_battery, LV_ALIGN_LEFT_MID, -48, 0); // 48 because of font size

    watchface_digital_update_time(false);
    watchface_digital_check_update_battery(false);

    digital_timer = lv_timer_create(watchface_digital_tick, DIGITAL_WATCHFACE_UPDATE_RATE_MS, NULL);
    lv_obj_add_event_cb(digital, watchface_digital_remove_timer, LV_EVENT_DELETE, NULL);
    return digital;
}

void watchface_digital_update_time(bool optimized)
{
    //Get current time - down to the microsecond
    struct timeval now;
    gettimeofday(&now, NULL);
    struct tm *tm_struct = localtime(&now.tv_sec);
    uint8_t hour = (tm_struct->tm_hour);
    uint8_t minute = (tm_struct->tm_min);
    uint8_t second = (tm_struct->tm_sec);

    // The actual year is returned from 1900 but since we do % 100 we don't need to add that
    // Otherwise the full year would be ((tm_struct->tm_year) + 1900)
    uint8_t year = (tm_struct->tm_year) % 100;
    uint8_t mon = (tm_struct->tm_mon) + 1;
    uint8_t day = tm_struct->tm_mday;

    uint8_t yday = tm_struct->tm_yday;

    if (!optimized){
        lv_label_set_text_fmt(label_hour, "%02d", hour&0x1F);
        lv_label_set_text_fmt(label_minute, "%02d", minute&0x3F);
        lv_label_set_text_fmt(label_second, "%02d", second&0x3F);
        lv_label_set_text_fmt(label_date, "%02d.%02d.%02d", day&0x1F, mon&0xF, year);
    }

    else{
        if (last_hour != hour){
            last_hour = hour;
            lv_label_set_text_fmt(label_hour, "%02d", hour&0x1F);

            if (last_yday != yday){
                last_yday = yday;
                lv_label_set_text_fmt(label_date, "%02d.%02d.%02d", day&0x1F, mon&0xF, year);
            }
        }

        if (last_minute != minute){
            last_minute = minute;
            lv_label_set_text_fmt(label_minute, "%02d", minute&0x3F);
        }

        if (last_second != second){
            last_second = second;
            lv_label_set_text_fmt(label_second, "%02d", second&0x3F);
        }
    }
}

void watchface_digital_update_battery(uint8_t icon_index)
{
    last_battery_index = icon_index;

    const char* icon;

    switch (icon_index) {
        case 0:
            icon = PLAJTIME_BATTERY_EMPTY;
            break;
        case 1:
            icon = PLAJTIME_BATTERY_1;
            break;
        case 2:
            icon = PLAJTIME_BATTERY_2;
            break;
        case 3:
            icon = PLAJTIME_BATTERY_FULL;
            break;
        default:
            icon = PLAJTIME_BATTERY_EMPTY;
            break;
    }

    lv_label_set_text(label_battery, icon);
}

void watchface_digital_update_charging_status(bool charging)
{
    last_charging = charging;

    if (charging){
        lv_label_set_text(label_charging_indicator, PLAJTIME_CHARGING);
    }
    else{
        lv_label_set_text(label_charging_indicator, "");
    }
}

void watchface_digital_check_update_battery(bool optimized)
{
    battery_state_t battery_state;
    get_battery_state(&battery_state);

    supply_state_t supply_state;
    get_supply_state(&supply_state);

    uint8_t battery_percent = battery_state.percent;
    uint8_t icon_index = battery_percent / 25;

    // Handle edge case where 100 / 25 = 4
    if (icon_index > 3) icon_index = 3;

    bool charging = (supply_state.voltage > 2000);

    if (!optimized || last_battery_index != icon_index || last_charging != charging){
        watchface_digital_update_battery(icon_index);
        watchface_digital_update_charging_status(charging);
    }
}

void watchface_digital_tick(lv_timer_t * timer){
    watchface_digital_update_time(true);
    watchface_digital_check_update_battery(true);
}

void watchface_digital_remove_timer(lv_event_t * event){
    lv_timer_delete(digital_timer);
}
