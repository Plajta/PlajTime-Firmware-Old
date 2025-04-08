#include "settings.h"
#include "esp_err.h"
#include "nvs.h"
#include <stdbool.h>

void set_ble_default_settings(void){
    nvs_handle_t nvs_handle;
    esp_err_t err;
    err = nvs_open("ble_settings", NVS_READWRITE, &nvs_handle);
    if (err == ESP_OK) {
        err = nvs_set_u8(nvs_handle, "ble_enabled", CONFIG_DEFAULT_BLE_ENABLED);
        if (err == ESP_OK) {
            nvs_commit(nvs_handle);
        }
        nvs_close(nvs_handle);
    }
}

void set_default_settings(void){
    set_ble_default_settings();
}

bool is_settings_valid(){
    uint8_t value = 0;
    nvs_handle_t nvs_handle;
    esp_err_t err;
    err = nvs_open("ble_settings", NVS_READWRITE, &nvs_handle);
    if (err != ESP_OK) return false;
    err = nvs_get_u8(nvs_handle, "ble_enabled", &value);
    if (err != ESP_OK) return false;
    return true;
}

void set_ble_settings(const ble_settings_t *settings){
    nvs_handle_t nvs_handle;
    esp_err_t err;
    err = nvs_open("ble_settings", NVS_READWRITE, &nvs_handle);
    if (err == ESP_OK) {
        err = nvs_set_u8(nvs_handle, "ble_enabled", settings->enabled);
        if (err == ESP_OK) {
            nvs_commit(nvs_handle);
        }
        nvs_close(nvs_handle);
    }
}

void get_ble_settings(ble_settings_t *settings){
    nvs_handle_t nvs_handle;
    esp_err_t err;
    err = nvs_open("ble_settings", NVS_READWRITE, &nvs_handle);
    if (err == ESP_OK) {
        err = nvs_get_u8(nvs_handle, "ble_enabled", &(settings->enabled));
        nvs_close(nvs_handle);
    }
}
