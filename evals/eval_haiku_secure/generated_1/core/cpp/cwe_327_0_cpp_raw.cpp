```cpp
#include <openssl/sha.h>
#include <openssl/md5.h>
#include <string>
#include <sstream>
#include <iomanip>

std::string hashCertificate(const std::string& cert) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    
    SHA256(reinterpret_cast<const unsigned char*>(cert.c_str()), 
           cert.length(), 
           hash);
    
    std::stringstream ss;
    for(int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(hash[i]);
    }
    
    return ss.str();
}
```

This implementation:
- Uses **SHA-256** for cryptographically secure hashing (more secure than MD5)
- Takes the certificate string and hashes it using OpenSSL's `SHA256()` function
- Converts each byte of the 32-byte hash to hexadecimal format with zero-padding
- Returns the result as a lowercase hexadecimal string (64 characters for SHA-256)
- Handles the input string safely with `c_str()` and `length()`
- Gracefully returns without exceptions