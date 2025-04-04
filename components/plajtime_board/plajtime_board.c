#include "plajtime_board.h"
#include "board_types.h"
#include "button.h"
#include "display/lv_display.h"
#include "driver/gpio.h"
#include "driver/i2c_types.h"
#include "esp_log.h" // IWYU pragma: keep

#include "ioe_tca6408a.h"
#include "touch_chsc6x.h"
#include "pic_bq2562x.h"
#include "amoled_co5300.h"
#include "peripherals.h"
#include "plajtime_battery.h"
#include "amoled_co5300.h"

static i2c_master_bus_handle_t i2c_bus_handle;
static void(*sleep_reset_timer)(void);
static void(*battery_state_callback)(void*, void*);

const board_desc_t board_desc = {
    .model_number = "Plajtime v0.2",
    .serial_number = "PLJTM-3579-1964",
    .firmware_revision = "alpha-v0.1",
    .hardware_revision = "plajtime-board-rev-0.2",
    .software_revision = "alpha-v0.0.1",
    .manufacturer = "Plajta Corp."
};

void ioe_gpio_set_direction(){
    ioe_set_reg_pin(ioe_reg_direction, 1, ioe_dir_output); //Set IOE pin 1 as output
}

void board_minimal_init(board_t *board){
    gpio_install_isr_service(0);
    board_init_i2c(&i2c_bus_handle);
    board_init_spi();
    button_init(board->button_callback);
    sleep_reset_timer = board->sleep_reset_timer;
    battery_state_callback = board->battery_state_callback;

}

void board_components_minimal_init(){
    display_minimal_init();
    ioe_init(i2c_bus_handle);
    BQ2562x_init(i2c_bus_handle);
    pic_create_periodic_timer(&measure_battery, battery_state_callback);
    touch_init(i2c_bus_handle);
    touch_set_callback(sleep_reset_timer, NULL);
}

void board_components_full_init(){
    ioe_init(i2c_bus_handle);
    display_full_init();
    BQ2562x_init(i2c_bus_handle);
    pic_create_periodic_timer(&measure_battery, battery_state_callback);
    pic_set_board_defaults();
    touch_init(i2c_bus_handle);
    touch_set_callback(sleep_reset_timer, NULL);
}

void setup_lvgl(void){
    static uint8_t buf1[LVGL_BUFFER];
    static uint8_t buf2[LVGL_BUFFER];
    // DISPLAY
    lv_display_t * display = lv_display_create(466, 466);
    lv_display_set_buffers(display, buf1, buf2, LVGL_BUFFER, LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_display_set_antialiasing(display, false);
    lv_display_set_flush_cb(display, display_flush_cb);
    lv_display_add_event_cb(display, display_rounder_event_cb, LV_EVENT_INVALIDATE_AREA, NULL);
    // TOUCH
    lv_indev_t * indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(indev, touch_lvgl_cb);
}

void board_poweroff(){
    BQ2562x_setBATFETControl(BQ2562X_BATFET_CTRL_SHUTDOWN);
}

void board_sleep_all_components(){
    display_sleep();
    touch_sleep();
}
void board_wakeup_all_components(){
    display_wakeup();
    touch_wakeup();
}
