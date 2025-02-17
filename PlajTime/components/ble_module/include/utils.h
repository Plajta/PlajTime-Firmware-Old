#ifndef UTILS_H
#define UTILS_H

#define CHECK_ERROR(rc, msg) \
    if ((rc) != ESP_OK) { \
        ESP_LOGE(TAG, "%s, error code: %d", (msg), (rc)); \
        return rc; \
    }
#define CHECK_ERROR_NO_RETURN(rc, msg) \
    if ((rc) != ESP_OK) { \
        ESP_LOGE(TAG, "%s, error code: %d", (msg), (rc)); \
        return; \
    }

#define SECONDS_FRACTIONS_TO_US(fractions) ((fractions) * 1000000 / 256)

#endif
