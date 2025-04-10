#include "settings.h"
#include "nvs.h"
#include <stdbool.h>

#define DEFAULT_BLE_SETTINGS { .enabled = CONFIG_DEFAULT_BLE_ENABLED }

#define SETTINGS_KEY "settings"
#define BLE_SETTINGS_ENABLED_KEY "ble_enabled"

static bool settings_changed = false;
static nvs_handle_t settings_nvs_handle;



bool is_settings_valid(){
    uint8_t value = 0;
    nvs_handle_t nvs_handle;
    esp_err_t err;
    err = nvs_open(SETTINGS_KEY, NVS_READWRITE, &nvs_handle);
    if (err != ESP_OK) return false;
    err = nvs_get_u8(nvs_handle, BLE_SETTINGS_ENABLED_KEY, &value);
    if (err != ESP_OK) return false;
    return true;
}
void open_settings(){
    nvs_open(SETTINGS_KEY, NVS_READWRITE, &settings_nvs_handle);
}
void close_settings(){
    nvs_close(settings_nvs_handle);
}

void get_settings(settings_t *settings){
    nvs_get_u8(settings_nvs_handle, BLE_SETTINGS_ENABLED_KEY, &(settings->ble->enabled));
}

bool are_settings_match_flash(const settings_t *settings){
    settings_t settings_in_flash;
    get_settings(&settings_in_flash);
    if (settings->ble != NULL){
        if (settings_in_flash.ble->enabled == settings->ble->enabled)
            return true;
    }
    return false;
}

void set_settings(const settings_t *settings){
    if (are_settings_match_flash(settings)) return;
    if (settings->ble != NULL){
        nvs_set_u8(settings_nvs_handle, BLE_SETTINGS_ENABLED_KEY, settings->ble->enabled);
        settings_changed = true;
    }
}

void commit_settings(void){
    if (!settings_changed) return;
    nvs_commit(settings_nvs_handle);
    settings_changed = false;
    nvs_close(settings_nvs_handle);
}


void set_default_settings(void){
    ble_settings_t default_ble_settings = DEFAULT_BLE_SETTINGS;
    settings_t default_settings = {
        .ble = &default_ble_settings,
    };
    open_settings();
    set_settings(&default_settings);
    commit_settings();
}
