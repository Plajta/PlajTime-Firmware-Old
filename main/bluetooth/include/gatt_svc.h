#ifndef GATT_SVR_H
#define GATT_SVR_H

#define SECONDS_FRACTIONS_TO_US(fractions) ((fractions) * 1000000 / 256)

int gatt_svc_init(void);

#endif
