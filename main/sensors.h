#ifndef HSG_SENSORS_H
#define HSG_SENSORS_H

typedef struct {
    char name[32];
    double data;
} HSG_Reading;

int get_sensor_data(
    HSG_Reading readings[],
    int max_readings
);

#endif
