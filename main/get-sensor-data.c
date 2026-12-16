#include "hsg.h"
#include <stdio.h>

/* Gateway's own sensors. Replace with actual local sensor-driver calls. */
int get_sensor_data(HSG_Reading r[], int max)
{
    if (!r || max < 1) return -1;
    snprintf(r[0].name, HSG_NAME_LEN, "gateway_status");
    r[0].value = 1.0f; /* 1 means the gateway program is running */
    return 1;
}
