#ifndef BUTTON_H
#define BUTTON_H

#define BTN_GPIO GPIO_NUM_9
#define BUTTON_TASK_STACK_SIZE 2048
#define BUTTON_COOLDOWN_MS 100
#define BUTTON_HOLD_MS 500

void button_init(void);

#endif
