#include "board.h"
#include "button.h"
#include "driver/gpio.h"
#include "driver/i2c_types.h"
#include "esp_err.h"
#include "esp_sleep.h"
#include "esp_log.h" // IWYU pragma: keep
#include "sleep.h"
#include "ioe_tca6408a.h"
#include "touch_chsc6x.h"
#include "pic_bq2562x.h"
#include "amoled_co5300.h"
#include "peripherals.h"
#include "ble_module.h"
#include "battery.h"
#include "utils_module.h"

static const char* TAG = "Board";

void ioe_gpio_set_direction(){
    ioe_set_reg_pin(ioe_reg_direction, 1, ioe_dir_output); //Set IOE pin 1 as output
}

void btn_callback(int event){
    static bool sleep = true;
    switch (event) {
        case BUTTON_STATE_CLICKED:
            if (sleep){
                CHECK_ERROR_NO_RETURN(sleep_all(), "Failed to put all to sleep");
                sleep = false;
            }
            else {
                wake_up_all();
                CHECK_ERROR_NO_RETURN(sleep = true, "Failed to put all to sleep");
            }
        break;
        case BUTTON_STATE_HOLD:
            BQ2562x_setBATFETControl(BQ2562X_BATFET_CTRL_SHUTDOWN);
        break;
    }
}

esp_err_t board_minimal_init(i2c_master_bus_handle_t * i2c_bus_handle){
    CHECK_ERROR(init_nvs(), "Failed to init NVS");
    CHECK_ERROR(gpio_install_isr_service(0), "Failed to install gpio isr service");
    CHECK_ERROR(board_init_i2c(i2c_bus_handle), "Failed to init i2c");
    CHECK_ERROR(board_init_spi(), "Failed to init spi");
    CHECK_ERROR(button_init(btn_callback), "Failed to init button");
    CHECK_ERROR(sleep_init(), "Failed to init sleep");
    return ESP_OK;
}

esp_err_t board_minimal_init_components(i2c_master_bus_handle_t i2c_bus_handle){
    CHECK_ERROR(display_minimal_init(), "Failed to init display");
    ioe_init(i2c_bus_handle);
    BQ2562x_init(i2c_bus_handle);
    pic_create_periodic_timer(&meassure_battery);
    CHECK_ERROR(touch_init(i2c_bus_handle), "Failed to init touch");
    return ESP_OK;
}

esp_err_t board_full_init_components(i2c_master_bus_handle_t i2c_bus_handle){
    ioe_init(i2c_bus_handle);
    CHECK_ERROR(display_full_init(), "Failed to init display");
    BQ2562x_init(i2c_bus_handle);
    pic_create_periodic_timer(&meassure_battery);
    pic_set_board_defaults();
    CHECK_ERROR(touch_init(i2c_bus_handle), "Failed to init touch");
    return ESP_OK;
}

esp_err_t board_init(void) {
    i2c_master_bus_handle_t i2c_bus_handle;
    CHECK_ERROR(board_minimal_init(&i2c_bus_handle), "Failed to init board");
    switch (esp_sleep_get_wakeup_cause()) {
        case ESP_SLEEP_WAKEUP_GPIO:
            CHECK_ERROR(board_minimal_init_components(i2c_bus_handle), "Failed to init components");
            CHECK_ERROR(wake_up_all(), "Failed to wake up all");
            break;
        case ESP_SLEEP_WAKEUP_TIMER:
            BQ2562x_init(i2c_bus_handle);
            meassure_battery(); // yeah, its bad, it must wait while data isn't done then check and sleep
            esp_deep_sleep_start();
            break;
        default:
            CHECK_ERROR(board_full_init_components(i2c_bus_handle), "Failed to init components");
            CHECK_ERROR(ble_init(), "Failed to init ble");
    }
    return ESP_OK;
}
