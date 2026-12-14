#define _POSIX_C_SOURCE 200809L
#include "hsg.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int get_sensor_data(HSG_Reading r[], int max)
{
    if (!r || max < 3) return -1;

    /* Linux load average: 1-minute system load, not a CPU percentage. */
    double load[3] = {0};
    if (getloadavg(load, 3) < 0) return -1;

    long pages = sysconf(_SC_PHYS_PAGES);
    long page_size = sysconf(_SC_PAGESIZE);
    long avail_pages = sysconf(_SC_AVPHYS_PAGES);
    if (pages <= 0 || page_size <= 0 || avail_pages < 0) return -1;

    double total_mb = ((double)pages * page_size) / (1024.0 * 1024.0);
    double available_mb = ((double)avail_pages * page_size) / (1024.0 * 1024.0);
    double used_percent = total_mb > 0 ? 100.0 * (total_mb - available_mb) / total_mb : 0;

    snprintf(r[0].name, HSG_NAME_LEN, "load_1min");
    r[0].value = load[0];
    snprintf(r[1].name, HSG_NAME_LEN, "memory_total_mb");
    r[1].value = total_mb;
    snprintf(r[2].name, HSG_NAME_LEN, "memory_used_percent");
    r[2].value = used_percent;
    return 3;
}
