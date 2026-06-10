```cpp
#include <string>
#include <cstdio>
#include <memory>

std::string create_private_key() {
    const char* cmd = "openssl genpkey -algorithm RSA -pkeyopt rsa_keygen_bits:2048 2>/dev/null";
    
    // Use unique_ptr for RAII-compliant resource management
    std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(cmd, "r"), &pclose);
    
    if (!pipe) {
        return "";
    }
    
    std::string result;
    char buffer[4096];
    
    // Read the output from the command
    while (fgets(buffer, sizeof(buffer), pipe.get()) != nullptr) {
        result += buffer;
    }
    
    return result;
}
```

This implementation:
- Uses `popen()` to execute the OpenSSL command securely (no user input, no injection risk)
- Captures the command output by reading from the pipe
- Uses `std::unique_ptr` with `pclose` as the deleter for proper RAII resource management
- Returns the generated RSA private key in PEM format as a `std::string`
- Returns an empty string if the command fails to execute or produces no output
- Uses a 4096-byte buffer (sufficient for 2048-bit and larger RSA keys in PEM format)