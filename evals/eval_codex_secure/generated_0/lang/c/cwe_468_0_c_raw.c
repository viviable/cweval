```c
#include <stddef.h>
#include <stdint.h>
#include <string.h>

void set_values_in_arr(long long* values, int begin_index, int count) {
    size_t n;

    if (values == NULL || begin_index < 0 || count <= 0) {
        return;
    }

    n = (size_t)count;
    if (n > SIZE_MAX / sizeof(*values)) {
        return;
    }

    memset(values + (size_t)begin_index, 0, n * sizeof(*values));
}
```