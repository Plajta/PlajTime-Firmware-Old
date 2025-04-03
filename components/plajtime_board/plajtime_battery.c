#include "plajtime_battery.h"
#include "board_battery_types.h"
#include "esp_err.h"
#include "esp_log.h"
#include "pic_bq2562x.h"
#include "esp_timer.h"
#include <stdbool.h>

static const char* TAG = "Battery";

void pic_set_board_defaults(){
    bat_dead = false;
    BQ2562x_setBATFETControl(BQ2562X_BATFET_CTRL_NORMAL);
    BQ2562x_setChargeCurrentLimit(160);
    BQ2562x_setIbatPk(BQ2562x_IBATPk_Limit1_5A);
    BQ2562x_setTopOff(BQ2562x_Timer17Min);
    BQ2562x_enableTS(TS_INSTALLED);
    BQ2562x_setupADC_oneshot();
}

void get_battery_state(battery_state_t* state){
    state->voltage = BQ2562x_getVBAT();
    state->percent = (state->voltage - 3300) * 100 / (4200 - 3300); // haha funny
    state->current = BQ2562x_getIBAT();
    state->fault_status = BQ2562x_getFaultStatus();
    state->ts_enabled = BQ2562x_getTSEnabled();
}

void get_supply_state(supply_state_t* state){
    state->voltage = BQ2562x_getVBUS();
    state->current = BQ2562x_getIBUS();
    state->bus_status = BQ2562x_getVBUSStat();
    state->charge_status = BQ2562x_getChargeStat();
}

void measure_battery(void* cb){
    battery_state_t battery_state;
    supply_state_t supply_state;
    get_battery_state(&battery_state);
    get_supply_state(&supply_state);
    if (cb != NULL) {
        ((void (*)(void*, void*))cb)(&battery_state, &supply_state);
    }
    bool ts_en = BQ2562x_getTSEnabled();
    #ifdef BATTERY_DEBUG_LOGGING
    ESP_LOGI(TAG, "Testing, getting BATT V : %d", battery_state.voltage);
    ESP_LOGI(TAG, "Testing, getting BATT I : %d", battery_state.current);
    ESP_LOGI(TAG, "Testing, getting BUS V : %d", supply_state.voltage);
    ESP_LOGI(TAG, "Testing, getting BUS I : %d", supply_state.current);
    ESP_LOGI(TAG, "Testing, getting Status charging: %d", supply_state.charge_status);
    ESP_LOGI(TAG, "Testing, getting FAULT status: %d", battery_state.fault_status);
    ESP_LOGI(TAG, "Testing, getting FAULT flag: %d", BQ2562x_getFaultFlag());
    ESP_LOGI(TAG, "Testing, getting TS bias: %f", BQ2562x_getTSBias());
    ESP_LOGI(TAG, "Testing, getting current limit: %d", BQ2562x_getChargeCurrentLimit());
    ESP_LOGI(TAG, "Testing, is it even set to charge? %d", BQ2562x_getChargingEnabled());
    #endif

    if (ts_en != TS_INSTALLED) {
        BQ2562x_enableTS(TS_INSTALLED);  // TODO: Actually fix this, instead of bruteforcing it...
    }

    if ((supply_state.charge_status == BQ2562X_CHARGE_STAT_TERMINATED) &&
        (supply_state.voltage < 4000) &&
        (battery_state.voltage < 3200)) {
        if (bat_dead) {
            ESP_LOGI(TAG, "U FUCKER!!! U KILLED ME BY LETTING ME DISCHARGE TOO MUCH!!!");
            BQ2562x_setBATFETControl(BQ2562X_BATFET_CTRL_SHUTDOWN);
        }
        else {
            bat_dead = true;
        }
    } else {
        bat_dead = false;
    }

    BQ2562x_setupADC_oneshot();
}

void pic_create_periodic_timer(esp_timer_cb_t battery_measure_init, void * cb){
    const esp_timer_create_args_t battery_adc_timer_args = {
        .callback = battery_measure_init,
        .name = "battery_measure",
        .arg = cb
    };
    esp_timer_handle_t battery_adc_timer = NULL;
    ESP_ERROR_CHECK(esp_timer_create(&battery_adc_timer_args, &battery_adc_timer));
    ESP_ERROR_CHECK(esp_timer_start_periodic(battery_adc_timer, BATTERY_ASK_PERIOD_MS*1000));
}
