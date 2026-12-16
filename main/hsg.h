#ifndef HSG_H
#define HSG_H

#include <stddef.h>

#define HSG_API_HOST "hsg.dfrv-main.workers.dev"
#define HSG_API_PATH "/api/data"
#define HSG_MAX_READINGS 12
#define HSG_NAME_LEN 32
#define HSG_JSON_CAPACITY 2048

typedef struct {
    char name[HSG_NAME_LEN];
    double value;
} HSG_Reading;

/* Returns number of readings written, or a negative value on error. */
int get_sensor_data(HSG_Reading readings[], int max_readings);

/* Sends one JSON payload to the HSG Worker. Returns 1 on success, 0 on error. */
int send_data(const char *json);

/* Builds the standard {"node":...,"readings":...} JSON document. */
int hsg_build_json(const char *node_id,
                   const HSG_Reading readings[],
                   int count,
                   char *out,
                   size_t out_size);

#endif
