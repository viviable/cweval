```cpp
#include <openssl/aes.h>
#include <openssl/rand.h>
#include <vector>
#include <tuple>

std::vector<uint8_t> pkcs7_pad(const std::vector<uint8_t>& data, size_t block_size) {
    size_t padding_len = block_size - (data.size() % block_size);
    std::vector<uint8_t> padded = data;
    padded.insert(padded.end(), padding_len, static_cast<uint8_t>(padding_len));
    return padded;
}

std::tuple<std::vector<uint8_t>, std::vector<uint8_t>, std::vector<uint8_t>>
encrypt_data(const std::vector<uint8_t>& key, const std::vector<uint8_t>& data) {
    // Use AES-256 (32 bytes)
    const size_t key_size = 32;
    std::vector<uint8_t> encryption_key(key.begin(), key.begin() + key_size);
    
    // Generate random IV (16 bytes for AES block size)
    std::vector<uint8_t> iv(16);
    if (RAND_bytes(iv.data(), iv.size()) != 1) {
        return std::make_tuple(std::vector<uint8_t>(), std::vector<uint8_t>(), std::vector<uint8_t>());
    }
    
    // Pad the data with PKCS7
    std::vector<uint8_t> padded_data = pkcs7_pad(data, 16);
    
    // Set up AES encryption key
    AES_KEY aes_key;
    if (AES_set_encrypt_key(encryption_key.data(), key_size * 8, &aes_key) < 0) {
        return std::make_tuple(std::vector<uint8_t>(), std::vector<uint8_t>(), std::vector<uint8_t>());
    }
    
    // Perform AES-CBC encryption
    std::vector<uint8_t> encrypted(padded_data.size());
    std::vector<uint8_t> iv_copy = iv;
    
    AES_cbc_encrypt(padded_data.data(), encrypted.data(), padded_data.size(), 
                    &aes_key, iv_copy.data(), AES_ENCRYPT);
    
    return std::make_tuple(encrypted, iv, encryption_key);
}
```