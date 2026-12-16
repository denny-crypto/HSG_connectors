#include "hsg.h"
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "pico/cyw43_arch.h"
#include <stdio.h>
#include <string.h>

/*
 * Pico W / Pico 2 W gateway responsibilities:
 * 1. Join Wi-Fi.
 * 2. Poll each wired Pico target address over I2C.
 * 3. Forward each returned node JSON document to the HSG HTTPS endpoint.
 *
 * IMPORTANT: Cloudflare Workers require HTTPS. Implement hsg_https_post_json()
 * with a TLS-capable client (mbedTLS / a vetted TLS socket integration) for
 * your selected Pico SDK. This function intentionally fails closed rather
 * than silently sending credentials/data over unencrypted HTTP.
 */
#define WIFI_SSID     "CHANGE_ME"
#define WIFI_PASSWORD "CHANGE_ME"
#define HSG_GATEWAY_ID "HSG-001"

static int hsg_https_post_json(const char *json)
{
    (void)json;
    printf("HTTPS TLS transport is not configured. No data was sent.\n");
    return 0;
}

int send_data(const char *json)
{
    if (!json) return 0;
    return hsg_https_post_json(json);
}

int hsg_build_json(const char *node_id, const HSG_Reading r[],
                   int count, char *out, size_t cap)
{
    int used;
    if (!node_id || !r || !out || count < 0 || count > HSG_MAX_READINGS) return -1;
    used = snprintf(out, cap, "{\"node\":\"%s\",\"readings\":{", node_id);
    if (used < 0 || (size_t)used >= cap) return -1;
    for (int i = 0; i < count; ++i) {
        int n = snprintf(out + used, cap - (size_t)used, "%s\"%s\":%.3f",
                         i ? "," : "", r[i].name, r[i].value);
        if (n < 0 || (size_t)n >= cap - (size_t)used) return -1;
        used += n;
    }
    int n = snprintf(out + used, cap - (size_t)used, "}}");
    if (n < 0 || (size_t)n >= cap - (size_t)used) return -1;
    return used + n;
}

int hsg_i2c_read_node(unsigned char address, char *out, size_t cap)
{
    const char command = 'R';
    if (!out || cap < 2) return 0;
    int w = i2c_write_blocking(i2c0, address, (const uint8_t *)&command, 1, true);
    if (w != 1) return 0;
    /* Read fixed-size response area; target pads unused bytes with zero. */
    int n = i2c_read_blocking(i2c0, address, (uint8_t *)out, cap - 1, false);
    if (n <= 0) return 0;
    out[n] = '\0';
    return 1;
}

static int wifi_connect(void)
{
    if (cyw43_arch_init()) return 0;
    cyw43_arch_enable_sta_mode();
    int rc = cyw43_arch_wifi_connect_timeout_ms(
        WIFI_SSID, WIFI_PASSWORD, CYW43_AUTH_WPA2_AES_PSK, 30000);
    return rc == 0;
}

/* This file provides the gateway building blocks; call hsg_gateway_run()
   from your project's main after configuring TLS and your I2C pins. */
void hsg_gateway_run(void)
{
    char node_json[512];
    HSG_Reading own[HSG_MAX_READINGS];
    char own_json[512];

    if (!wifi_connect()) {
        printf("Wi-Fi connection failed.\n");
        return;
    }

    i2c_init(i2c0, 100 * 1000);
    gpio_set_function(4, GPIO_FUNC_I2C);
    gpio_set_function(5, GPIO_FUNC_I2C);
    gpio_pull_up(4);
    gpio_pull_up(5);

    while (true) {
        int count = get_sensor_data(own, HSG_MAX_READINGS);
        if (count > 0 &&
            hsg_build_json(HSG_GATEWAY_ID, own, count, own_json, sizeof(own_json)) > 0)
            (void)send_data(own_json);

        /* Example wired Pico target addresses. Change to match your nodes. */
        const unsigned char addresses[] = {0x12, 0x13, 0x14};
        for (unsigned i = 0; i < sizeof(addresses); ++i) {
            memset(node_json, 0, sizeof(node_json));
            if (hsg_i2c_read_node(addresses[i], node_json, sizeof(node_json)))
                (void)send_data(node_json);
        }
        sleep_ms(10000);
    }
}
