#include "hsg.h"
#include "hardware/i2c.h"
#include "hardware/irq.h"
#include "pico/stdlib.h"
#include <stdio.h>
#include <string.h>

/*
 * Wired Pico node role:
 * - This board is an I2C TARGET (slave) with a unique 7-bit address.
 * - Gateway writes 'R' to request a fresh JSON reading document.
 * - Gateway then reads the response bytes.
 *
 * This implementation uses the RP2040 I2C target interrupt registers.
 * For a production bus, add a length prefix, timeout/retry handling and CRC.
 */
#ifndef HSG_I2C_PORT
#define HSG_I2C_PORT i2c0
#endif
#ifndef HSG_I2C_ADDRESS
#define HSG_I2C_ADDRESS 0x12
#endif

static volatile bool request_pending = false;
static char response[256];
static volatile size_t response_len = 0;
static volatile size_t response_pos = 0;

static void hsg_i2c_irq(void)
{
    uint32_t status = i2c_get_hw(HSG_I2C_PORT)->intr_stat;

    if (status & I2C_IC_INTR_STAT_R_RX_FULL_BITS) {
        uint8_t command = (uint8_t)i2c_get_hw(HSG_I2C_PORT)->data_cmd;
        if (command == 'R') request_pending = true;
    }

    if (status & I2C_IC_INTR_STAT_R_RD_REQ_BITS) {
        uint8_t out = 0;
        if (response_pos < response_len)
            out = (uint8_t)response[response_pos++];
        i2c_get_hw(HSG_I2C_PORT)->data_cmd = out;
        i2c_get_hw(HSG_I2C_PORT)->clr_rd_req;
    }

    if (status & I2C_IC_INTR_STAT_R_STOP_DET_BITS)
        (void)i2c_get_hw(HSG_I2C_PORT)->clr_stop_det;
}

void hsg_i2c_node_init(void)
{
    i2c_init(HSG_I2C_PORT, 100 * 1000);
    gpio_set_function(4, GPIO_FUNC_I2C);
    gpio_set_function(5, GPIO_FUNC_I2C);
    gpio_pull_up(4);
    gpio_pull_up(5);
    i2c_set_slave_mode(HSG_I2C_PORT, true, HSG_I2C_ADDRESS);

    irq_set_exclusive_handler(I2C0_IRQ, hsg_i2c_irq);
    irq_set_enabled(I2C0_IRQ, true);
    i2c_get_hw(HSG_I2C_PORT)->intr_mask =
        I2C_IC_INTR_MASK_M_RX_FULL_BITS |
        I2C_IC_INTR_MASK_M_RD_REQ_BITS |
        I2C_IC_INTR_MASK_M_STOP_DET_BITS;
}

void hsg_i2c_node_poll(void)
{
    if (request_pending) {
        HSG_Reading r[HSG_MAX_READINGS];
        int n = get_sensor_data(r, HSG_MAX_READINGS);
        int used = snprintf(response, sizeof(response), "{\"node\":\"HSG-PICO\",\"readings\":{");
        for (int i = 0; i < n && n > 0 && used > 0 && (size_t)used < sizeof(response); ++i) {
            int k = snprintf(response + used, sizeof(response) - (size_t)used,
                             "%s\"%s\":%.3f", i ? "," : "", r[i].name, r[i].value);
            if (k < 0 || (size_t)k >= sizeof(response) - (size_t)used) break;
            used += k;
        }
        if (used > 0 && (size_t)used + 2 < sizeof(response)) {
            response[used++] = '}';
            response[used++] = '}';
            response[used] = '\0';
            response_len = (size_t)used;
            response_pos = 0;
        }
        request_pending = false;
    }
}
