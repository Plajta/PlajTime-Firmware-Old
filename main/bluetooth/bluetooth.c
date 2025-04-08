#include "bluetooth.h"
#include "esp_check.h"
#include "esp_err.h"
#include "esp_log.h"
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "host/ble_hs.h"
#include "nimble/nimble_port.h"
#include "gap.h"
#include "gatt_svc.h"

static const char* TAG = "BLE-MAIN";

static void set_nible_config(void) {
    ble_hs_cfg.sync_cb = adv_init;
    ble_hs_cfg.store_status_cb = ble_store_util_status_rr;
}

static void nimble_host_task(void *param) {
    ESP_LOGI(TAG, "nimble host task has been started!");
    nimble_port_run();
    vTaskDelete(NULL);
}

esp_err_t ble_init(void) {
    ESP_ERROR_CHECK_WITHOUT_ABORT(nimble_port_init());
    ESP_ERROR_CHECK_WITHOUT_ABORT(gap_init());
    ESP_ERROR_CHECK_WITHOUT_ABORT(gatt_svc_init());
    set_nible_config();
    xTaskCreate(nimble_host_task, "NimBLE Host", 4*1024, NULL, 5, NULL);
    return ESP_OK;
}
esp_err_t ble_deinit(){
    ESP_ERROR_CHECK_WITHOUT_ABORT(ble_gap_adv_stop());
    ESP_ERROR_CHECK_WITHOUT_ABORT(nimble_port_stop());
    ESP_ERROR_CHECK_WITHOUT_ABORT(nimble_port_deinit());
    return ESP_OK;
}

esp_err_t ble_sleep(void){
    return ble_deinit();
}

esp_err_t ble_wakeup(void){
    return ble_init();
}

esp_err_t ble_update_battery_level(uint8_t* level){
    ESP_RETURN_ON_ERROR(
        send_battery_level_notification(connection_handle, level),
        TAG,
        "Failed to send notification"
    );
    return ESP_OK;
}
