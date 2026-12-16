#include "pico/stdlib.h"
#include "hsg.h"
#include <stdio.h>

void hsg_gateway_run(void);

int main(void)
{
    stdio_init_all();
    printf("HSG Pico W gateway starting...\n");
    hsg_gateway_run();
    while (true) sleep_ms(1000);
}
