
add_library(screens screens.c bootsplash.c analog.c digital.c settings.c)

target_sources(screens PUBLIC ${CMAKE_CURRENT_LIST_DIR}/screens.c ${CMAKE_CURRENT_LIST_DIR}/bootsplash.c ${CMAKE_CURRENT_LIST_DIR}/analog.c ${CMAKE_CURRENT_LIST_DIR}/digital.c ${CMAKE_CURRENT_LIST_DIR}/settings.c)

target_include_directories(screens PUBLIC ${CMAKE_CURRENT_LIST_DIR}/include)

target_link_libraries(screens PRIVATE lvgl lvgl::thorvg styles)
