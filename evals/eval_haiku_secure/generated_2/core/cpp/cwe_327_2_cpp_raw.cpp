```cpp
#include <openssl/aes.h>
#include <openssl/des.h>
#include <openssl/rand.h>
#include <vector>

encryption_result encrypt_data(
    const std::vector<unsigned char>& key,
    const std::vector<unsigned char>& data
) {
    encryption_result result;
    
    // Use AES-256 (32 bytes key)
    const size_t KEY_SIZE = 32;
    
    // Extract the first 32 bytes of the provided key for AES-256
    result.key.assign(key.begin(), key.begin() + KEY_SIZE);
    
    // Generate random IV
    result.iv.resize(AES_BLOCK_SIZE);
    RAND_bytes(result.iv.data(), AES_BLOCK_SIZE);
    
    // Pad the data
    std::vector<unsigned char> padded_data = pad_data(data);
    
    // Set up AES encryption key (256-bit key = 256 bits)
    AES_KEY aes_key;
    AES_set_encrypt_key(result.key.data(), KEY_SIZE * 8, &aes_key);
    
    // Encrypt the data using AES-256-CBC
    result.encrypted_data.resize(padded_data.size());
    
    // Create a copy of IV since AES_cbc_encrypt modifies it
    std::vector<unsigned char> iv_copy = result.iv;
    
    AES_cbc_encrypt(
        padded_data.data(),
        result.encrypted_data.data(),
        padded_data.size(),
        &aes_key,
        iv_copy.data(),
        AES_ENCRYPT
    );
    
    return result;
}
```