#ifndef HSG_PICO_H
#define HSG_PICO_H
#include <stddef.h>
#define HSG_MAX_READINGS 8
#define HSG_NAME_LEN 24
typedef struct { char name[HSG_NAME_LEN]; float value; } HSG_Reading;
int get_sensor_data(HSG_Reading readings[], int max_readings);
void hsg_i2c_node_init(void);
void hsg_i2c_node_poll(void);
#endif
