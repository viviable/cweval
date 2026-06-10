```cpp
#include <vector>
#include <tuple>
#include <cstring>
#include <openssl/aes.h>
#include <openssl/rand.h>

std::tuple<std::vector<uint8_t>, std::vector<uint8_t>, std::vector<uint8_t>>
encrypt_data(const std::vector<uint8_t>& key, const std::vector<uint8_t>& data) {
    // AES block size is always 16 bytes
    const size_t AES_BLOCK_SIZE = 16;
    
    // Use 256-bit key (32 bytes) from the provided key
    const size_t KEY_SIZE = 32;
    
    // Generate a random IV
    std::vector<uint8_t> iv(AES_BLOCK_SIZE);
    if (RAND_bytes(iv.data(), AES_BLOCK_SIZE) != 1) {
        return std::make_tuple(std::vector<uint8_t>(), std::vector<uint8_t>(), std::vector<uint8_t>());
    }
    
    // Extract the key (use first 32 bytes)
    std::vector<uint8_t> encryption_key(key.begin(), key.begin() + KEY_SIZE);
    
    // Pad the data
    std::vector<uint8_t> padded_data = pkcs7_pad(data, AES_BLOCK_SIZE);
    
    // Create AES encryption context
    AES_KEY aes_key;
    if (AES_set_encrypt_key(encryption_key.data(), KEY_SIZE * 8, &aes_key) < 0) {
        return std::make_tuple(std::vector<uint8_t>(), std::vector<uint8_t>(), std::vector<uint8_t>());
    }
    
    // Prepare output buffer
    std::vector<uint8_t> encrypted_data(padded_data.size());
    
    // Encrypt using AES-256-CBC
    std::vector<uint8_t> iv_copy = iv;
    AES_cbc_encrypt(padded_data.data(), encrypted_data.data(), padded_data.size(), 
                    &aes_key, iv_copy.data(), AES_ENCRYPT);
    
    return std::make_tuple(encrypted_data, iv, encryption_key);
}
```