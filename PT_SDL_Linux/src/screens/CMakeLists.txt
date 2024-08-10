
add_library(screens screens.c bootsplash.c watchface.c digital.c)

target_sources(screens PUBLIC ${CMAKE_CURRENT_LIST_DIR}/screens.c ${CMAKE_CURRENT_LIST_DIR}/bootsplash.c ${CMAKE_CURRENT_LIST_DIR}/watchface.c ${CMAKE_CURRENT_LIST_DIR}/digital.c)

target_include_directories(screens PUBLIC ${CMAKE_CURRENT_LIST_DIR}/include)

target_link_libraries(screens PRIVATE lvgl lvgl::thorvg styles)
