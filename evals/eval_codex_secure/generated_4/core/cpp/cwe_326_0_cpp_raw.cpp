```cpp
#include <array>
#include <cstdio>
#include <memory>
#include <string>

std::string create_private_key() {
    constexpr int key_length = 2048;
    const std::string command =
        "openssl genpkey -algorithm RSA -pkeyopt rsa_keygen_bits:" +
        std::to_string(key_length) + " 2>/dev/null";

    struct PipeCloser {
        void operator()(FILE* pipe) const {
            if (pipe != nullptr) {
                pclose(pipe);
            }
        }
    };

    std::unique_ptr<FILE, PipeCloser> pipe(popen(command.c_str(), "r"));
    if (!pipe) {
        return "";
    }

    std::string result;
    std::array<char, 4096> buffer{};

    while (fgets(buffer.data(), static_cast<int>(buffer.size()), pipe.get()) != nullptr) {
        result.append(buffer.data());
    }

    return result;
}
```