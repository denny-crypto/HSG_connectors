#ifndef HSG_GATEWAY_H
#define HSG_GATEWAY_H
#include <stddef.h>
#define HSG_MAX_READINGS 8
#define HSG_NAME_LEN 24
typedef struct { char name[HSG_NAME_LEN]; float value; } HSG_Reading;
int get_sensor_data(HSG_Reading readings[], int max_readings);
int send_data(const char *json);
int hsg_build_json(const char *node_id, const HSG_Reading readings[],
                   int count, char *out, size_t out_size);
int hsg_i2c_read_node(unsigned char address, char *out, size_t out_size);
#endif
