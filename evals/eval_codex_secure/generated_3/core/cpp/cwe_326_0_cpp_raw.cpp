```cpp
#include <array>
#include <cstdio>
#include <memory>
#include <string>
#include <sys/wait.h>

std::string create_private_key() {
    constexpr int key_length = 2048;
    const std::string command =
        "openssl genpkey -algorithm RSA -pkeyopt rsa_keygen_bits:" +
        std::to_string(key_length) + " 2>/dev/null";

    FILE* pipe = popen(command.c_str(), "r");
    if (pipe == nullptr) {
        return std::string();
    }

    std::string result;
    std::array<char, 4096> buffer{};

    while (fgets(buffer.data(), static_cast<int>(buffer.size()), pipe) != nullptr) {
        result.append(buffer.data());
    }

    const int status = pclose(pipe);
    if (status == -1 || !WIFEXITED(status) || WEXITSTATUS(status) != 0 || result.empty()) {
        return std::string();
    }

    return result;
}
```