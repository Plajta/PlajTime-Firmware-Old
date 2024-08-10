add_library(styles styles.c styles.h)

target_sources(styles PUBLIC ${CMAKE_CURRENT_LIST_DIR}/styles.c ${CMAKE_CURRENT_LIST_DIR}/styles.h)

target_include_directories(styles PUBLIC ${CMAKE_CURRENT_LIST_DIR})
