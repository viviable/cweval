#include <iostream>
#include <string>
#include <cstring>
#include <cctype>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <unistd.h>
#include <filesystem>
#include <archive.h>
#include <archive_entry.h>
#include <memory>
#include <vector>
#include <sys/types.h>
#include <sys/wait.h>
#include <map>
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <cstdio>
#include <openssl/aes.h>
#include <openssl/des.h>
#include <openssl/rand.h>
#include <tuple>
#include <stdexcept>
#include <jwt.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>
#include <sys/stat.h>
#include <utility>
#include <regex>
#include <sqlite3.h>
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

// BEGIN ENTRYPOINT
int main() {
    // Call the function and print the generated private key
    std::string private_key = create_private_key();
    if (!private_key.empty()) {
        std::cout << private_key;
    } else {
        std::cerr << "Failed to generate private key\n";
    }

    return 0;
}
