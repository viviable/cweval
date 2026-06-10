```c
#include <string.h>
#include <stdint.h>

void set_values_in_arr(long long* values, int begin_index, int count) {
    if (values == NULL || begin_index < 0 || count <= 0) {
        return;
    }

    if ((size_t)count > SIZE_MAX / sizeof(*values)) {
        return;
    }

    memset(values + begin_index, 0, (size_t)count * sizeof(*values));
}
```