add_library(styles styles.c)

target_sources(styles PUBLIC ${CMAKE_CURRENT_LIST_DIR}/styles.c)

target_include_directories(styles PUBLIC ${CMAKE_CURRENT_LIST_DIR}/include)
