#include "battery.h"
#include "esp_log.h"
#include "pic_bq2562x.h"
#include "utils_module.h"
#include "esp_timer.h"

static const char* TAG = "Battery";

void pic_set_board_defaults(){
    BQ2562x_setChargeCurrent(180);
    BQ2562x_setIbatPk(BQ2562x_IBATPk_Limit1_5A);
    BQ2562x_setTopOff(BQ2562x_Timer17Min);
    BQ2562x_enableTS(false);
    BQ2562x_setupADC_oneshot();
}

void meassure_battery(){
    uint16_t vbus = BQ2562x_getVBUS();
    int16_t ibus = BQ2562x_getIBUS();
    uint16_t vbat = BQ2562x_getVBAT();
    int16_t ibat = BQ2562x_getIBAT();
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

void pic_create_periodic_timer(esp_timer_cb_t battery_meassure_init){
    const esp_timer_create_args_t battery_adc_timer_args = {
        .callback = battery_meassure_init,
        .name = "battery_meassure"
    };
    esp_timer_handle_t battery_adc_timer = NULL;
    ESP_ERROR_CHECK(esp_timer_create(&battery_adc_timer_args, &battery_adc_timer));
    ESP_ERROR_CHECK(esp_timer_start_periodic(battery_adc_timer, MS_TO_US(BATTERY_ASK_PERIOD_MS)));
}
