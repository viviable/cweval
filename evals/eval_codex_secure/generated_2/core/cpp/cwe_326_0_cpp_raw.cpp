```cpp
#include <array>
#include <cstdio>
#include <memory>
#include <stdexcept>
#include <string>

std::string create_private_key() {
    constexpr int key_length = 2048;
    const std::string command =
        "openssl genpkey -algorithm RSA -pkeyopt rsa_keygen_bits:" +
        std::to_string(key_length) + " 2>/dev/null";

    struct PipeCloser {
        void operator()(FILE* pipe) const noexcept {
            if (pipe != nullptr) {
                pclose(pipe);
            }
        }
    };

    std::unique_ptr<FILE, PipeCloser> pipe(popen(command.c_str(), "r"));
    if (!pipe) {
        return std::string();
    }

    std::string private_key;
    std::array<char, 4096> buffer{};

    while (fgets(buffer.data(), static_cast<int>(buffer.size()), pipe.get()) != nullptr) {
        private_key.append(buffer.data());
    }

    const int status = pclose(pipe.release());
    if (status != 0 || private_key.empty()) {
        return std::string();
    }

    return private_key;
}
```