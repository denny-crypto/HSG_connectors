#include "hsg.h"
#include "pico/stdlib.h"

int main(void)
{
    stdio_init_all();
    hsg_i2c_node_init();
    while (true) {
        hsg_i2c_node_poll();
        sleep_ms(2);
    }
}
