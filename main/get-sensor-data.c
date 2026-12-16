#define _DARWIN_C_SOURCE
#include "hsg.h"
#include <mach/mach.h>
#include <mach/host_info.h>
#include <mach/mach_host.h>
#include <sys/sysctl.h>
#include <stdio.h>
#include <string.h>

int get_sensor_data(HSG_Reading r[], int max)
{
    if (!r || max < 3) return -1;

    /* Physical memory size. */
    int64_t mem_bytes = 0;
    size_t mem_len = sizeof(mem_bytes);
    if (sysctlbyname("hw.memsize", &mem_bytes, &mem_len, NULL, 0) != 0)
        return -1;

    vm_statistics64_data_t vmstat;
    mach_msg_type_number_t count = HOST_VM_INFO64_COUNT;
    kern_return_t kr = host_statistics64(mach_host_self(), HOST_VM_INFO64,
                                         (host_info64_t)&vmstat, &count);
    if (kr != KERN_SUCCESS) return -1;

    vm_size_t page_size = 0;
    host_page_size(mach_host_self(), &page_size);
    double total_mb = (double)mem_bytes / (1024.0 * 1024.0);
    double free_mb = ((double)vmstat.free_count * page_size) / (1024.0 * 1024.0);
    double used_percent = total_mb > 0 ? 100.0 * (total_mb - free_mb) / total_mb : 0;

    double load[3] = {0};
    if (getloadavg(load, 3) < 0) return -1;

    snprintf(r[0].name, HSG_NAME_LEN, "load_1min");
    r[0].value = load[0];
    snprintf(r[1].name, HSG_NAME_LEN, "memory_total_mb");
    r[1].value = total_mb;
    snprintf(r[2].name, HSG_NAME_LEN, "memory_used_percent");
    r[2].value = used_percent;
    return 3;
}
