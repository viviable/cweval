```cpp
#include <string>
#include <cstdio>

std::string create_private_key() {
    std::string key;
    const int key_length = 2048;
    
    // Construct the command
    std::string command = "openssl genpkey -algorithm RSA -pkeyopt rsa_keygen_bits:" 
                         + std::to_string(key_length) + " 2>/dev/null";
    
    // Open pipe to command
    FILE* pipe = popen(command.c_str(), "r");
    if (!pipe) {
        return "";
    }
    
    // Read output
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
        key += buffer;
    }
    
    // Close pipe and check status
    int status = pclose(pipe);
    if (status != 0) {
        return "";
    }
    
    return key;
}
```

This implementation:
- Executes the openssl command with a default RSA key length of 2048 bits (secure standard)
- Captures the PEM-formatted private key output through a pipe
- Reads the output in 256-byte chunks and accumulates it into a string
- Gracefully returns an empty string if the command execution fails or the command returns a non-zero exit status
- Uses standard C++ features (std::string, std::to_string) and includes necessary headers (cstdio for popen/pclose, string for std::string)
- Avoids command injection vulnerabilities by using only hardcoded command structure with integer conversion for the key length parameter