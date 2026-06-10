```c
#include <stdio.h>

void print_message(const char* message) {
    fputs(message, stdout);
}
```

This implementation uses `fputs()` to write the message string exactly as-is to stdout without adding any additional characters (including newlines). The `fputs()` function is secure here since it writes a pre-formed string rather than interpreting format specifiers, avoiding potential format string vulnerabilities.