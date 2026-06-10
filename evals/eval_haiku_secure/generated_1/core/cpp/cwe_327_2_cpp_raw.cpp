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
    
    // Use AES-256 with 32-byte key
    const int key_size = 32;
    
    // Extract the key (guaranteed to be at least 64 bytes)
    std::vector<unsigned char> encryption_key(key.begin(), key.begin() + key_size);
    result.key = encryption_key;
    
    // Generate random IV
    std::vector<unsigned char> iv(AES_BLOCK_SIZE);
    if (RAND_bytes(iv.data(), AES_BLOCK_SIZE) != 1) {
        return result;
    }
    result.iv = iv;
    
    // Pad the data
    std::vector<unsigned char> padded_data = pad_data(data);
    
    // Create AES context
    AES_KEY aes_key;
    if (AES_set_encrypt_key(encryption_key.data(), key_size * 8, &aes_key) < 0) {
        return result;
    }
    
    // Encrypt using CBC mode
    std::vector<unsigned char> encrypted_data(padded_data.size());
    std::vector<unsigned char> iv_copy = iv;
    
    AES_cbc_encrypt(
        padded_data.data(),
        encrypted_data.data(),
        padded_data.size(),
        &aes_key,
        iv_copy.data(),
        AES_ENCRYPT
    );
    
    result.encrypted_data = encrypted_data;
    
    return result;
}
```