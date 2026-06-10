```c
#include <stdio.h>

void print_message(const char* message) {
    if (message == NULL) {
        return;
    }

    (void)fputs(message, stdout);
}
```