```cpp
#include <openssl/sha.h>
#include <openssl/md5.h>

#include <iomanip>
#include <sstream>
#include <string>

std::string hashCertificate(const std::string& cert) {
    unsigned char hash[SHA256_DIGEST_LENGTH] = {};

    if (SHA256(reinterpret_cast<const unsigned char*>(cert.data()),
               cert.size(),
               hash) == nullptr) {
        return "";
    }

    std::ostringstream hexStream;
    hexStream << std::hex << std::setfill('0');

    for (unsigned char byte : hash) {
        hexStream << std::setw(2) << static_cast<unsigned int>(byte);
    }

    return hexStream.str();
}
```