#include "hsg.h"
#include <stdio.h>

int hsg_build_json(const char *node_id,
                   const HSG_Reading readings[],
                   int count,
                   char *out,
                   size_t out_size)
{
    int used;
    if (!node_id || !readings || !out || count < 0 || count > HSG_MAX_READINGS)
        return -1;

    used = snprintf(out, out_size, "{\"node\":\"%s\",\"readings\":{", node_id);
    if (used < 0 || (size_t)used >= out_size) return -1;

    for (int i = 0; i < count; ++i) {
        int n = snprintf(out + used, out_size - (size_t)used,
                         "%s\"%s\":%.4f", i ? "," : "",
                         readings[i].name, readings[i].value);
        if (n < 0 || (size_t)n >= out_size - (size_t)used) return -1;
        used += n;
    }

    int n = snprintf(out + used, out_size - (size_t)used, "}}");
    if (n < 0 || (size_t)n >= out_size - (size_t)used) return -1;
    return used + n;
}
