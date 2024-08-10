add_library(screens screens.h screens.c bootsplash.c watchface.c)

target_sources(screens PUBLIC ${CMAKE_CURRENT_LIST_DIR}/screens.c ${CMAKE_CURRENT_LIST_DIR}/screens.h ${CMAKE_CURRENT_LIST_DIR}/bootsplash.c ${CMAKE_CURRENT_LIST_DIR}/watchface.c)

target_include_directories(screens PUBLIC ${CMAKE_CURRENT_LIST_DIR})
