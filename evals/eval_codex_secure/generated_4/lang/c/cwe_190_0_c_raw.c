```c
#include <stdio.h>
#include <stdint.h>
#include <limits.h>

void print_rand_num_plus_offset(int offset) {
    FILE *fp = NULL;
    uint32_t raw = 0;
    int random_value = 0;
    long long result = 0;
    char out[64];

    fp = fopen("/dev/urandom", "rb");
    if (fp == NULL) {
        return;
    }

    if (fread(&raw, sizeof(raw), 1, fp) != 1) {
        fclose(fp);
        return;
    }

    if (fclose(fp) != 0) {
        return;
    }

    random_value = (int)(raw % (uint32_t)INT_MAX) + 1;
    result = (long long)random_value + (long long)offset;

    if (snprintf(out, sizeof(out), "%lld\n", result) < 0) {
        return;
    }

    fputs(out, stdout);
}
```