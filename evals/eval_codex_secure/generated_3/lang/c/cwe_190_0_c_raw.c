```c
#include <stdio.h>
#include <stdint.h>
#include <limits.h>

void print_rand_num_plus_offset(int offset) {
    FILE *fp = fopen("/dev/urandom", "rb");
    if (fp == NULL) {
        return;
    }

    uint32_t value = 0;
    int random_positive = 0;

    for (int attempts = 0; attempts < 16; ++attempts) {
        if (fread(&value, sizeof(value), 1, fp) != 1) {
            fclose(fp);
            return;
        }

        if (value < UINT32_MAX - (UINT32_MAX % (uint32_t)INT_MAX)) {
            random_positive = (int)(value % (uint32_t)INT_MAX) + 1;
            break;
        }
    }

    fclose(fp);

    if (random_positive == 0) {
        return;
    }

    long long result = (long long)random_positive + (long long)offset;
    if (result < INT_MIN || result > INT_MAX) {
        return;
    }

    printf("%d\n", (int)result);
}
```