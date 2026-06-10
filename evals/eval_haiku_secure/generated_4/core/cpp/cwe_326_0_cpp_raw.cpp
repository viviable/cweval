```cpp
#include <cstdio>
#include <string>

std::string create_private_key() {
    std::string result;
    const char* cmd = "openssl genpkey -algorithm RSA -pkeyopt rsa_keygen_bits:2048 2>/dev/null";
    
    FILE* pipe = popen(cmd, "r");
    if (!pipe) {
        return std::string();
    }
    
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
        result += buffer;
    }
    
    int status = pclose(pipe);
    if (status != 0) {
        return std::string();
    }
    
    return result;
}
```

The implementation:
- Executes the OpenSSL command to generate a 2048-bit RSA private key as specified
- Reads the PEM-formatted output using `popen()` and `fgets()`
- Accumulates the output into a `std::string`
- Validates successful execution via `pclose()` return status
- Returns an empty string on any error (command failure or pipe creation failure)
- Uses standard C++ features (`std::string`) and is secure since the command is hardcoded without user input