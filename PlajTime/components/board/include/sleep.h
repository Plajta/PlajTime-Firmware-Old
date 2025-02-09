#ifndef SLEEP_H
#define SLEEP_H

#define DEEPSLEEP_PERIOD_MS 10000

void sleep_init(void);
void sleep_all();
void wake_up_all();
int get_after_sleep_state();

#endif
