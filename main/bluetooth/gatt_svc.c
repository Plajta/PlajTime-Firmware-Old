#include "esp_check.h"
#include "host/ble_hs.h"
#include "services/gatt/ble_svc_gatt.h"
#include "gatt_svc.h"
#include <stdint.h>
#include <sys/time.h>
#include "host/ble_gatt.h"

#include "board_battery_types.h"
#include "board_types.h"
#include "board.h"
#include "notifications_service.h"

static const char* TAG = "BLE-GATT";

// Service UUIDs
static const ble_uuid16_t device_info_service_uuid = BLE_UUID16_INIT(0x180A);
static const ble_uuid16_t date_service_uuid = BLE_UUID16_INIT(0x1805);
static const ble_uuid16_t alert_notifications_service_uuid = BLE_UUID16_INIT(0x1811);
static const ble_uuid16_t battery_service_uuid = BLE_UUID16_INIT(0x180F);
// Characteristic UUIDs
static const ble_uuid16_t model_number_uuid = BLE_UUID16_INIT(0x2A24);
static const ble_uuid16_t serial_number_uuid = BLE_UUID16_INIT(0x2A25);
static const ble_uuid16_t firmware_revision_uuid = BLE_UUID16_INIT(0x2A26);
static const ble_uuid16_t hardware_revision_uuid = BLE_UUID16_INIT(0x2A27);
static const ble_uuid16_t software_revision_uuid = BLE_UUID16_INIT(0x2A28);
static const ble_uuid16_t manufacturer_uuid = BLE_UUID16_INIT(0x2A29);
static const ble_uuid16_t date_characteristic_uuid = BLE_UUID16_INIT(0x2A2B);
static const ble_uuid16_t alert_notify_control_point_uuid = BLE_UUID16_INIT(0x2A44);
static const ble_uuid16_t new_alert_uuid = BLE_UUID16_INIT(0x2A46);
static const ble_uuid16_t battery_level_uuid = BLE_UUID16_INIT(0x2A19);
// Characteristic handles
static uint16_t model_number_handle;
static uint16_t serial_number_handle;
static uint16_t firmware_revision_handle;
static uint16_t hardware_revision_handle;
static uint16_t software_revision_handle;
static uint16_t manufacturer_handle;
static uint16_t date_characteristic_handle;
static uint16_t alert_control_point_handle;
static uint16_t new_alert_handle;
static uint16_t battery_level_handle;
// Subscription access flags
static bool is_battery_level_subscribed = false;

int device_info_access_cb(uint16_t conn_handle, uint16_t attr_handle, struct ble_gatt_access_ctxt *ctxt, void *arg) {
    //TODO: don't hardcode this values


    if (ctxt->op == BLE_GATT_ACCESS_OP_READ_CHR) {
        if (attr_handle == model_number_handle) {
            os_mbuf_append(ctxt->om, board_desc.model_number, strlen(board_desc.model_number));
            ESP_LOGI(TAG, "Read model number value");
            return 0;
        }
        if (attr_handle == serial_number_handle) {
            os_mbuf_append(ctxt->om, board_desc.serial_number, strlen(board_desc.serial_number));
            ESP_LOGI(TAG, "Read serial number value");
            return 0;
        }
        if (attr_handle == firmware_revision_handle) {
            os_mbuf_append(ctxt->om, board_desc.firmware_revision, strlen(board_desc.firmware_revision));
            ESP_LOGI(TAG, "Read firmware revision value");
            return 0;
        }
        if (attr_handle == hardware_revision_handle) {
            os_mbuf_append(ctxt->om, board_desc.hardware_revision, strlen(board_desc.hardware_revision));
            ESP_LOGI(TAG, "Read hardware revision value");
            return 0;
        }
        if (attr_handle == software_revision_handle) {
            os_mbuf_append(ctxt->om, board_desc.software_revision, strlen(board_desc.software_revision));
            ESP_LOGI(TAG, "Read software revision value");
            return 0;
        }
        if (attr_handle == manufacturer_handle) {
            os_mbuf_append(ctxt->om, board_desc.manufacturer, strlen(board_desc.manufacturer));
            ESP_LOGI(TAG, "Read manufacturer value");
            return 0;
        }
    }
    return BLE_HS_EINVAL;
}

static int date_access_cb(uint16_t conn_handle, uint16_t attr_handle, struct ble_gatt_access_ctxt *ctxt, void *arg) {
    int rc = 0;
    if (ctxt->op == BLE_GATT_ACCESS_OP_WRITE_CHR) {
        if (attr_handle == date_characteristic_handle) {
            if (ctxt->om->om_len == 10) {
                uint8_t *data = ctxt->om->om_data;
                struct tm timeinfo;
                timeinfo.tm_year = ((data[1] << 8) | data[0]) - 1900;
                timeinfo.tm_mon = data[2] - 1;
                timeinfo.tm_mday = data[3];
                timeinfo.tm_hour = data[4];
                timeinfo.tm_min = data[5];
                timeinfo.tm_sec = data[6];
                timeinfo.tm_wday = data[7] % 7;
                struct timeval tv = {
                    .tv_sec = mktime(&timeinfo),
                    .tv_usec = SECONDS_FRACTIONS_TO_US(data[8])
                };
                ESP_LOGI(TAG, "Received Time: Year: %i, Mon: %i, day: %i, Hour: %i, Min: %i, Sec: %i, WDay: %i, Usec: %li",
                    timeinfo.tm_year + 1900, timeinfo.tm_mon + 1, timeinfo.tm_wday, timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec, timeinfo.tm_wday, tv.tv_usec);
                settimeofday(&tv, NULL);
                return rc;
            }
        }
    }
    ESP_LOGE(TAG, "Invalid operation or attribute handle");
    return -1;
}


void procedure_notification(message_t *msg, const uint8_t *data, uint16_t len) {
    if (len <= 2) {
        // Not enough data
        return;
    }

    char line[len];
    int alert_len = len - 2;
    if (alert_len >= sizeof(line)) {
        alert_len = sizeof(line) - 1; // Prevent overflow
    }
    memcpy(line, &data[2], alert_len);
    line[alert_len] = '\0';

    const char *sep = "\x1F";
    char *saveptr;
    char *token = strtok_r(line, sep, &saveptr);

    int field = 0;
    while (token != NULL) {
        switch (field) {
            case 0:
                strncpy(msg->app, token, sizeof(msg->app) - 1);
                msg->app[sizeof(msg->app) - 1] = '\0';
                break;
            case 1:
                strncpy(msg->sender, token, sizeof(msg->sender) - 1);
                msg->sender[sizeof(msg->sender) - 1] = '\0';
                break;
            case 2:
                strncpy(msg->text, token, sizeof(msg->text) - 1);
                msg->text[sizeof(msg->text) - 1] = '\0';
                break;
            default:
                // Ignore extra fields
                break;
        }
        token = strtok_r(NULL, sep, &saveptr);
        field++;
    }
}

static int notification_alert_access_cb(uint16_t conn_handle, uint16_t attr_handle, struct ble_gatt_access_ctxt *ctxt, void *arg) {
    int rc = 0;
    if (ctxt->op == BLE_GATT_ACCESS_OP_WRITE_CHR) {
        if (attr_handle == alert_control_point_handle) {
            uint8_t *data = ctxt->om->om_data;
            uint16_t len = ctxt->om->om_len;
            if (len > 1) {
                ESP_LOGI(TAG, "Received Control Point Command: 0x%02X", data[0]);
                ESP_LOGI(TAG, "Received Control Point Category: 0x%02X", data[1]);
            } else {
                ESP_LOGE(TAG, "Received empty control point write");
                rc = -1;
            }
            return rc;
        }
        if (attr_handle == new_alert_handle) {
            uint8_t *data = ctxt->om->om_data;
            uint16_t len = ctxt->om->om_len;
            message_t msg;
            ESP_LOGI(TAG, "Received new alert length: %d", len);
            if (len > 1) {
                // ESP_LOGI(TAG, "Received alert: 0x%02X", data[0]); // Message type
                // ESP_LOGI(TAG, "Received alert: 0x%02X", data[1]); // Message count
                procedure_notification(&msg, data, len);
                notifications_service_set_new_message(&msg);
            } else {
                ESP_LOGE(TAG, "Received empty alert write");
                rc = -1;
            }
            return rc;
        }
    }

    ESP_LOGE(TAG, "Invalid operation or attribute handle");
    return -1;
}

static int battery_level_access_cb(uint16_t conn_handle, uint16_t attr_handle, struct ble_gatt_access_ctxt *ctxt, void *arg){
    if (ctxt->op == BLE_GATT_ACCESS_OP_READ_CHR) {
        if (attr_handle == battery_level_handle) {
            battery_state_t battery_state;
            get_battery_state(&battery_state);
            uint8_t battery_level[1] = {battery_state.percent};
            os_mbuf_append(ctxt->om, &battery_level, sizeof(battery_level));
            ESP_LOGI(TAG, "Read model number value");
            return 0;
        }
    }
    return BLE_HS_EINVAL;
}

static const struct ble_gatt_svc_def gatt_service_table[] = {
    {.type = BLE_GATT_SVC_TYPE_PRIMARY,
     .uuid = &device_info_service_uuid.u,
     .characteristics =
        (struct ble_gatt_chr_def[]){
            {.uuid = &model_number_uuid.u,
                .access_cb = device_info_access_cb,
                .flags = BLE_GATT_CHR_F_READ,
                .val_handle = &model_number_handle},
            {.uuid = &serial_number_uuid.u,
                .access_cb = device_info_access_cb,
                .flags = BLE_GATT_CHR_F_READ,
                .val_handle = &serial_number_handle},
            {.uuid = &firmware_revision_uuid.u,
                .access_cb = device_info_access_cb,
                .flags = BLE_GATT_CHR_F_READ,
                .val_handle = &firmware_revision_handle},
            {.uuid = &hardware_revision_uuid.u,
                .access_cb = device_info_access_cb,
                .flags = BLE_GATT_CHR_F_READ,
                .val_handle = &hardware_revision_handle},
            {.uuid = &software_revision_uuid.u,
                .access_cb = device_info_access_cb,
                .flags = BLE_GATT_CHR_F_READ,
                .val_handle = &software_revision_handle},
            {.uuid = &manufacturer_uuid.u,
                .access_cb = device_info_access_cb,
                .flags = BLE_GATT_CHR_F_READ,
                .val_handle = &manufacturer_handle},
            {0}},
    },
    {.type = BLE_GATT_SVC_TYPE_PRIMARY,
     .uuid = &date_service_uuid.u,
     .characteristics =
        (struct ble_gatt_chr_def[]){
            {.uuid = &date_characteristic_uuid.u,
                .access_cb = date_access_cb,
                .flags = BLE_GATT_CHR_F_WRITE,
                .val_handle = &date_characteristic_handle},
            {0}},
    },
    {.type = BLE_GATT_SVC_TYPE_PRIMARY,
     .uuid = &alert_notifications_service_uuid.u,
     .characteristics =
        (struct ble_gatt_chr_def[]){
            {.uuid = &alert_notify_control_point_uuid.u,
                .access_cb = notification_alert_access_cb,
                .flags = BLE_GATT_CHR_F_WRITE,
                .val_handle = &alert_control_point_handle},
            {.uuid = &new_alert_uuid.u,
                .access_cb = notification_alert_access_cb,
                .flags = BLE_GATT_CHR_F_WRITE,
                .val_handle = &new_alert_handle},
            {0}
        },
    },
    {.type = BLE_GATT_SVC_TYPE_PRIMARY,
     .uuid = &battery_service_uuid.u,
     .characteristics =
        (struct ble_gatt_chr_def[]){
            {.uuid = &battery_level_uuid.u,
                .access_cb = battery_level_access_cb,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &battery_level_handle},
            {0}
        },
    },
    {
        0, /* No more services. */
    },
};

esp_err_t gatt_svc_init(void) {
    ble_svc_gatt_init();
    ESP_RETURN_ON_ERROR(
        ble_gatts_count_cfg(gatt_service_table),
        TAG,
        "Failed to adjust host configuration"
    );
    ESP_RETURN_ON_ERROR(
        ble_gatts_add_svcs(gatt_service_table),
        TAG,
        "Failed to queue service definitions"
    );
    return ESP_OK;
}

void on_subscribe_gatt_cb(uint16_t attr_handle, uint8_t cur_notify) {
    if (attr_handle == battery_level_handle) {
        if (cur_notify){
            ESP_LOGI(TAG, "Battery level notification subscribed");
            is_battery_level_subscribed = true;
        }
        else{
            ESP_LOGI(TAG, "Battery level notification unsubscribed");
            is_battery_level_subscribed = false;
        }
    }
}

esp_err_t send_battery_level_notification(uint16_t conn_handle, uint8_t * level) {
    if (is_battery_level_subscribed) {
        struct os_mbuf *om = ble_hs_mbuf_from_flat(level, sizeof(level));
        ESP_RETURN_ON_ERROR(
            ble_gatts_notify_custom(conn_handle, battery_level_handle, om),
            TAG,
            "Failed to send notification"
        );
    }
    return ESP_OK;
}
