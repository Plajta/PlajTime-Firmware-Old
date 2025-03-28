idf_component_register(
SRCS
    "PlajTime.c"
    "gui/gui.c" "gui/screens/analog.c" "gui/screens/digital.c"
    "board/board.c"
INCLUDE_DIRS
    "."
    "gui/include" "gui/screens/include"
    "board/include"
REQUIRES
    board_types
    nvs_flash
)
