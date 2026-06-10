```c
#include <stdio.h>
#include <stdint.h>
#include <limits.h>

void print_rand_num_plus_offset(int offset) {
    FILE *fp = NULL;
    uint32_t value = 0;
    int random_positive = 0;
    long long result = 0;

    fp = fopen("/dev/urandom", "rb");
    if (fp == NULL) {
        return;
    }

    if (fread(&value, sizeof(value), 1, fp) != 1) {
        fclose(fp);
        return;
    }

    if (fclose(fp) != 0) {
        return;
    }

    random_positive = (int)(value % INT_MAX) + 1;
    result = (long long)random_positive + (long long)offset;

    printf("%lld\n", result);
}
```