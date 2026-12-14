#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "sensors.h"
#include "communication.h"

#define NODE_ID "HSG-001"
#define MAX_READINGS 20

int main(void)
{
    HSG_Reading readings[MAX_READINGS];
    char json[2048];

    printf("================================\n");
    printf("       HSG SENSOR NODE\n");
    printf("================================\n");

    printf("Node ID: %s\n", NODE_ID);

    while (1)
    {
        int count = get_sensor_data(readings, MAX_READINGS);

        if (count < 0 || count > MAX_READINGS)
        {
            printf("Sensor reading failed!\n");
            return 1;
        }

        int position = snprintf(
            json,
            sizeof(json),
            "{\"node\":\"%s\",\"readings\":{",
            NODE_ID
        );

        for (int i = 0; i < count; i++)
        {
            int written = snprintf(
                json + position,
                sizeof(json) - position,
                "%s\"%s\":%.2f",
                i == 0 ? "" : ",",
                readings[i].name,
                readings[i].data
            );

            if (written < 0 || written >= (int)(sizeof(json) - position))
            {
                printf("JSON buffer too small!\n");
                return 1;
            }

            position += written;
        }

        if (position + 3 >= (int)sizeof(json))
        {
            printf("JSON buffer too small!\n");
            return 1;
        }

        snprintf(json + position, sizeof(json) - position, "}}");

        printf("\nSending sensor data:\n%s\n", json);

        if (send_data(json))
        {
            printf("Data sent successfully!\n");
        }
        else
        {
            printf("Failed to send data!\n");
        }

        printf("\nWaiting 10 seconds...\n");

        #ifdef _WIN32
            Sleep(10000);
        #else
            sleep(10);
        #endif
    }

    return 0;
}
