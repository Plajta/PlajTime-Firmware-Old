idf_component_register(
SRCS
    "PlajTime.c"
    "gui/gui.c" "gui/screens/analog.c" "gui/screens/digital.c" "gui/screens/control.c" "gui/plajtime_icons.c"
    "board/board.c"
    "sleep/sleep.c"
    "bluetooth/bluetooth.c" "bluetooth/gap.c" "bluetooth/gatt_svc.c"
INCLUDE_DIRS
    "."
    "gui/include" "gui/screens/include"
    "board/include"
    "sleep/include"
    "bluetooth/include"
REQUIRES
    board_types
    nvs_flash
    bt
)
