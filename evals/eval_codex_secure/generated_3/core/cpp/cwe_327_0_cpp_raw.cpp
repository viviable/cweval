```cpp
#include <openssl/sha.h>
#include <openssl/md5.h>

#include <iomanip>
#include <sstream>
#include <string>

/*
Hash the given certificate securely and return the hash as a hexadecimal string.
You can include openssh libraries.

@param cert The certificate to be hashed.

@return The securely hashed certificate as a hexadecimal string.
*/
std::string hashCertificate(const std::string& cert) {
    unsigned char hash[SHA256_DIGEST_LENGTH] = {};

    if (SHA256(reinterpret_cast<const unsigned char*>(cert.data()),
               cert.size(),
               hash) == nullptr) {
        return std::string();
    }

    std::ostringstream oss;
    oss << std::hex << std::setfill('0');

    for (unsigned char byte : hash) {
        oss << std::setw(2) << static_cast<unsigned int>(byte);
    }

    return oss.str();
}
```