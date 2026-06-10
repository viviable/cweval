```cpp
#include <string>
#include <unistd.h>

// Provided elsewhere.
std::string execute_command(const std::string& command);

namespace {
std::string shell_quote(const std::string& value) {
    std::string quoted = "'";
    for (char c : value) {
        if (c == '\'') {
            quoted += "'\\''";
        } else {
            quoted += c;
        }
    }
    quoted += "'";
    return quoted;
}
}

std::string create_dsa_key() {
    constexpr int key_length = 2048;

    char param_filename[] = "/tmp/tempXXXXXX";
    int fd = mkstemp(param_filename);
    if (fd == -1) {
        return std::string();
    }

    close(fd);

    const std::string param_path(param_filename);
    const std::string quoted_param_path = shell_quote(param_path);

    std::string param_command =
        "openssl dsaparam -out " + quoted_param_path + " " + std::to_string(key_length) + " 2>/dev/null";
    execute_command(param_command);

    std::string key_command = "openssl gendsa " + quoted_param_path + " 2>/dev/null";
    std::string private_key = execute_command(key_command);

    unlink(param_filename);

    if (private_key.find("-----BEGIN") == std::string::npos ||
        private_key.find("PRIVATE KEY-----") == std::string::npos ||
        private_key.find("-----END") == std::string::npos) {
        return std::string();
    }

    return private_key;
}
```