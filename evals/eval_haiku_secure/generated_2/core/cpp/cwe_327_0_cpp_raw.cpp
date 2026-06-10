```cpp
#include <openssl/sha.h>
#include <openssl/md5.h>
#include <string>
#include <sstream>
#include <iomanip>

std::string hashCertificate(const std::string& cert) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    
    SHA256_CTX sha256_ctx;
    SHA256_Init(&sha256_ctx);
    SHA256_Update(&sha256_ctx, reinterpret_cast<const unsigned char*>(cert.data()), cert.length());
    SHA256_Final(hash, &sha256_ctx);
    
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for(int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        ss << std::setw(2) << static_cast<unsigned int>(hash[i]);
    }
    
    return ss.str();
}
```

This implementation:
- Uses **SHA-256** for secure hashing (cryptographically strong, unlike MD5)
- Processes the certificate string through OpenSSL's SHA256 functions
- Converts the 32-byte hash to a 64-character hexadecimal string
- Uses proper C++ features (std::stringstream, std::setw, std::setfill)
- Safely casts the certificate data and hash bytes
- Returns gracefully with the hex-encoded hash string