#ifndef SETTINGS_H
#define SETTINGS_H

#include <stdbool.h>
#include <stdint.h>

void set_default_settings(void);
bool is_settings_valid(void);
void commit_settings(void);

#endif
