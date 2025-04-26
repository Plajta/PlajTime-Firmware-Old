#include "notifications_service.h"
#include "esp_log.h"

const char *TAG = "NotificationsService";

void notifications_service_init() {
    ESP_LOGI(TAG, "Initializing Notifications Service");
}

void notifications_service_set_new_message(message_t* message) {
    ESP_LOGI(TAG, "App: %s, Sender: %s Text: %s,", message->app, message->sender, message->text);
}

void notifications_service_get_messages(message_t **messages){
    // Implement logic to retrieve messages
}
