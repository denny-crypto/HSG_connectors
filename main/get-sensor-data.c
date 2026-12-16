#include "hsg.h"
#include <stdio.h>

/*
 * Replace these example values with readings from the sensors physically
 * connected to THIS Pico. These are placeholders, not real measurements.
 */
int get_sensor_data(HSG_Reading r[], int max)
{
    if (!r || max < 2) return -1;
    snprintf(r[0].name, HSG_NAME_LEN, "temperature");
    r[0].value = 22.5f; /* TODO: read your temperature sensor */
    snprintf(r[1].name, HSG_NAME_LEN, "humidity");
    r[1].value = 45.0f; /* TODO: read your humidity sensor */
    return 2;
}
