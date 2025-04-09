#include "ble_settings.h"
#include "nvs.h"
#include <stdbool.h>

#define DEFAULT_BLE_SETTINGS { .enabled = CONFIG_DEFAULT_BLE_ENABLED }

#define BLE_SETTINGS_KEY "ble_settings"
#define BLE_SETTINGS_ENABLED_KEY "ble_enabled"

static bool ble_settings_changed = false;
static nvs_handle_t nvs_ble_handle;

bool is_ble_settings_valid(void){
    uint8_t value = 0;
    nvs_handle_t nvs_handle;
    esp_err_t err;
    err = nvs_open(BLE_SETTINGS_KEY, NVS_READWRITE, &nvs_handle);
    if (err != ESP_OK) return false;
    err = nvs_get_u8(nvs_handle, BLE_SETTINGS_ENABLED_KEY, &value);
    if (err != ESP_OK) return false;
    return true;
}

void open_ble_settings(){
    nvs_open(BLE_SETTINGS_KEY, NVS_READWRITE, &nvs_ble_handle);
}

void close_ble_settings(){
    nvs_close(nvs_ble_handle);
}

void get_ble_settings(ble_settings_t *settings){
    nvs_get_u8(nvs_ble_handle, BLE_SETTINGS_ENABLED_KEY, &(settings->enabled));
}

bool is_ble_settings_already_setted(const ble_settings_t *settings){
    ble_settings_t settings_in_flash;
    get_ble_settings(&settings_in_flash);
    if (settings_in_flash.enabled == settings->enabled)
        return true;
    return false;
}

void set_ble_settings(const ble_settings_t *settings){
    if (is_ble_settings_already_setted(settings)) return;
    ble_settings_changed = true;
    nvs_set_u8(nvs_ble_handle, BLE_SETTINGS_ENABLED_KEY, settings->enabled);
}

void commit_ble_settings(void){
    if (!ble_settings_changed) return;
    nvs_commit(nvs_ble_handle);
    ble_settings_changed = false;
    nvs_close(nvs_ble_handle);
}

void set_ble_default_settings(void){
    ble_settings_t default_settings = DEFAULT_BLE_SETTINGS;
    open_ble_settings();
    set_ble_settings(&default_settings);
    commit_ble_settings();
}
