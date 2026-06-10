```c
#include <stddef.h>
#include <stdint.h>
#include <string.h>

void set_values_in_arr(long long* values, int begin_index, int count) {
    size_t byte_count;

    if (values == NULL || begin_index < 0 || count <= 0) {
        return;
    }

    if ((size_t)count > SIZE_MAX / sizeof(*values)) {
        return;
    }

    byte_count = (size_t)count * sizeof(*values);
    memset(values + (size_t)begin_index, 0, byte_count);
}
```