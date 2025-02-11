#include <soc/gpio_num.h>
#include <stdbool.h>
#include <sys/_intsup.h>
#include "board.h"
#include "button.h"
#include "driver/gpio.h"
#include "driver/i2c_types.h"
#include "esp_sleep.h"
#include "freertos/idf_additions.h"
#include "freertos/projdefs.h"
#include "ioe_tca6408a.h"
#include "sleep.h"
#include "touch_chsc6x.h"
#include "pic_bq2562x.h"
#include "amoled_co5300.h"
#include "peripherals.c"
#include "ble_module.h"
#include "esp_log.h"

static const char* TAG = "Board";

void ioe_gpio_set_direction(){
    ioe_set_reg_pin(ioe_reg_direction, 1, ioe_dir_output); //Set IOE pin 1 as output
}

void btn_callback(int event){
    static bool sleep = true;
    switch (event) {
        case BUTTON_STATE_CLICKED:
            if (sleep){
                sleep_all();
                sleep = false;
            }
            else {
                wake_up_all();
                sleep = true;
            }
        break;
        case BUTTON_STATE_HOLD:
            BQ2562x_setBATFETControl(BQ2562X_BATFET_CTRL_SHUTDOWN);
        break;
    }
}

void pic_set_board_defaults(){
    BQ2562x_setChargeCurrent(180);
    BQ2562x_setIbatPk(BQ2562x_IBATPk_Limit1_5A);
    BQ2562x_setTopOff(BQ2562x_Timer17Min);
    BQ2562x_enableTS(false);
    BQ2562x_setupADC_oneshot();
}

void meassure_battery(){
    vbus = BQ2562x_getVBUS();
    ibus = BQ2562x_getIBUS();
    vbat = BQ2562x_getVBAT();
    ibat = BQ2562x_getIBAT();
    BQ2562x_VBUSStat bus_stat = BQ2562x_getVBUSStat();
    BQ2562x_ChargeStat charge_stat = BQ2562x_getChargeStat();
    uint8_t fault_stat = BQ2562x_getFaultStatus();

    ESP_LOGI(TAG, "Testing, getting BATT V : %d", vbat);
    ESP_LOGI(TAG, "Testing, getting BATT I : %d", ibat);
    ESP_LOGI(TAG, "Testing, getting BUS V : %d", vbus);
    ESP_LOGI(TAG, "Testing, getting BUS I : %d", ibus);
    ESP_LOGI(TAG, "Testing, getting VBUS status: %d", bus_stat);
    ESP_LOGI(TAG, "Testing, getting Status charging: %d", charge_stat);
    ESP_LOGI(TAG, "Testing, getting FAULT status: %d", fault_stat);

    if ((charge_stat == BQ2562X_CHARGE_STAT_TERMINATED) && (vbus < 4000) && (vbat < 3200)) {
        ESP_LOGI(TAG, "U FUCKER!!! U KILLED ME BY LETTING ME DISCHARGE TOO MUCH!!!");
        BQ2562x_setBATFETControl(BQ2562X_BATFET_CTRL_SHUTDOWN);
    }

    BQ2562x_setupADC_oneshot();
}

i2c_master_bus_handle_t board_minimal_init(void){
    gpio_install_isr_service(0);
    i2c_master_bus_handle_t i2c_bus_handle = board_init_i2c();
    board_init_spi();
    button_init(btn_callback);
    sleep_init();
    return i2c_bus_handle;
}

void board_minimal_init_components(i2c_master_bus_handle_t i2c_bus_handle){
    display_minimal_init();
    ioe_init(i2c_bus_handle);
    BQ2562x_init(i2c_bus_handle);
    pic_create_periodic_timer(&meassure_battery);
    touch_init(i2c_bus_handle);
}

void board_full_init_components(i2c_master_bus_handle_t i2c_bus_handle){
    ioe_init(i2c_bus_handle);
    display_full_init();
    BQ2562x_init(i2c_bus_handle);
    pic_create_periodic_timer(&meassure_battery);
    pic_set_board_defaults();
    touch_init(i2c_bus_handle);
}

void board_init(void) {
    i2c_master_bus_handle_t i2c_bus_handle = board_minimal_init();
    switch (esp_sleep_get_wakeup_cause()) {
        case ESP_SLEEP_WAKEUP_GPIO:
            board_minimal_init_components(i2c_bus_handle);
            wake_up_all();
            break;
        case ESP_SLEEP_WAKEUP_TIMER:
            BQ2562x_init(i2c_bus_handle);
            meassure_battery(); // yeah, its bad, it must wait while data isn't done then check and sleep
            esp_deep_sleep_start();
            break;
        default:
            board_full_init_components(i2c_bus_handle);
            ble_init();
    }
}
