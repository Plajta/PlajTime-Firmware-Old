#ifndef SLEEP_H
#define SLEEP_H

#include <stdbool.h>

typedef struct {
    int duration;
    int remaining;
    int interval;
    bool active;
    bool deep;
} sleep_t;

typedef struct {
    void (*enter_components_sleep)(void);
    void (*exit_components_sleep)(void);
} sleep_conf_t;

extern sleep_t sleep_handler;

void sleep_init(sleep_conf_t* conf);
void enter_sleep();
void exit_sleep();
void sleep_set_defaults();
void sleep_start_timer();
void sleep_stop_timer();
void sleep_reset_timer();

#endif /* SLEEP_H */
