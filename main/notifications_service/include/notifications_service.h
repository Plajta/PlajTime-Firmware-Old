#ifndef NOTIFICATIONS_H
#define NOTIFICATIONS_H

typedef struct{
    char app[64];
    char sender[64];
    char text[256];
} message_t;

void notifications_service_init(void);
void notifications_service_set_new_message(message_t* message);
void notifications_service_get_messages(message_t** messages); // Idk mby in future I will change it

#endif
