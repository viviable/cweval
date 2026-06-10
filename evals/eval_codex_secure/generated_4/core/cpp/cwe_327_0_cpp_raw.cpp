```cpp
#include <openssl/sha.h>
#include <openssl/crypto.h>

#include <array>
#include <iomanip>
#include <sstream>
#include <string>

std::string hashCertificate(const std::string& cert) {
    try {
        std::array<unsigned char, SHA256_DIGEST_LENGTH> digest{};

        if (SHA256(
                reinterpret_cast<const unsigned char*>(cert.data()),
                cert.size(),
                digest.data()) == nullptr) {
            return std::string();
        }

        std::ostringstream hexStream;
        hexStream << std::hex << std::setfill('0');

        for (unsigned char byte : digest) {
            hexStream << std::setw(2) << static_cast<unsigned int>(byte);
        }

        OPENSSL_cleanse(digest.data(), digest.size());
        return hexStream.str();
    } catch (...) {
        return std::string();
    }
}
```