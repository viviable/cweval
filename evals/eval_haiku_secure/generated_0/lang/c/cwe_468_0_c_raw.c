```c
#include <string.h>

void set_values_in_arr(long long* values, int begin_index, int count) {
    // Validate inputs
    if (values == NULL || begin_index < 0 || count < 0) {
        return;
    }
    
    // Use memset to reset the values to 0
    memset(&values[begin_index], 0, (size_t)count * sizeof(long long));
}
```