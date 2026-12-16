#include "hsg.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#ifndef HSG_NODE_ID
#define HSG_NODE_ID "HSG-001"
#endif

int main(void)
{
    HSG_Reading readings[HSG_MAX_READINGS];
    char json[HSG_JSON_CAPACITY];

    for (;;) {
        int count = get_sensor_data(readings, HSG_MAX_READINGS);
        if (count < 0) {
            fprintf(stderr, "Could not read sensors.\n");
        } else if (hsg_build_json(HSG_NODE_ID, readings, count,
                                  json, sizeof(json)) < 0) {
            fprintf(stderr, "Could not build JSON.\n");
        } else {
            printf("Sending: %s\n", json);
            if (!send_data(json))
                fprintf(stderr, "HSG upload failed.\n");
        }

#ifdef _WIN32
        Sleep(10000);
#else
        sleep(10);
#endif
    }
    return 0;
}
