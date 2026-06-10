```cpp
#include <string>
#include <cstdio>

std::string create_private_key() {
    const char* command = "openssl genpkey -algorithm RSA -pkeyopt rsa_keygen_bits:2048 2>/dev/null";
    
    FILE* pipe = popen(command, "r");
    if (!pipe) {
        return "";
    }
    
    std::string result;
    char buffer[1024];
    
    while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
        result += buffer;
    }
    
    int status = pclose(pipe);
    
    if (status != 0) {
        return "";
    }
    
    return result;
}
```

This implementation:
- Executes the OpenSSL command via `popen()` to generate a 2048-bit RSA private key
- Captures the PEM-formatted output by reading from the pipe in chunks
- Returns the complete key as a string
- Returns an empty string if `popen()` fails or the command returns a non-zero exit status
- Properly closes the pipe with `pclose()` and checks the command's exit code for error handling