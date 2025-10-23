idf_component_register(
SRCS
    "PlajTime.c"
    "gui/gui.c" "gui/screens/analog.c" "gui/screens/digital.c" "gui/screens/control.c" "gui/screens/flashlight.c" "gui/screens/notifications.c"
    "gui/fonts/plajtime_icons.c" "gui/fonts/azeret_mono_132.c" "gui/fonts/azeret_mono_48.c" "gui/fonts/azeret_mono_30.c"
    "board/board.c"
    "sleep/sleep.c"
    "bluetooth/bluetooth.c" "bluetooth/gap.c" "bluetooth/gatt_svc.c"
    "settings/settings.c"
    "notifications_service/notifications_service.c"
INCLUDE_DIRS
    "."
    "gui/include" "gui/screens/include"
    "board/include"
    "sleep/include"
    "bluetooth/include"
    "settings/include"
    "notifications_service/include"
REQUIRES
    board_types
    nvs_flash
    bt
    esp_timer
)
