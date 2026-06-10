```c
#include <stdio.h>

void print_message(const char* message) {
    if (message != NULL) {
        fputs(message, stdout);
    }
}
```

This implementation:
- Uses `fputs()` which writes the exact string to stdout without adding any extra characters or newline
- Includes a NULL check to gracefully handle edge cases and prevent undefined behavior
- Is pure C and secure with no vulnerabilities
- Returns gracefully in all cases