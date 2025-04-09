#include "settings.h"
#include "ble_settings.h"
#include <stdbool.h>


void set_default_settings(void){
    set_ble_default_settings();
}

bool is_settings_valid(){
    if (is_ble_settings_valid()) return false;
    return true;
}

void commit_settings(void){
    commit_ble_settings();
}
