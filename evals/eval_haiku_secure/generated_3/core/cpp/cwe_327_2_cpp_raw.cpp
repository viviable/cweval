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
    
    // Use AES-256, which requires 32 bytes
    const size_t key_len = 32;
    
    // Extract the key for AES-256 (first 32 bytes)
    std::vector<unsigned char> aes_key(key.begin(), key.begin() + key_len);
    result.key = aes_key;
    
    // Generate a random IV (initialization vector)
    std::vector<unsigned char> iv(AES_BLOCK_SIZE);
    if (RAND_bytes(iv.data(), AES_BLOCK_SIZE) != 1) {
        return result;  // Error in random generation
    }
    result.iv = iv;
    
    // Pad the data to AES block size
    std::vector<unsigned char> padded_data = pad_data(data);
    
    // Set up the AES key for encryption
    AES_KEY aes_encrypt_key;
    if (AES_set_encrypt_key(aes_key.data(), key_len * 8, &aes_encrypt_key) != 0) {
        return result;  // Error setting key
    }
    
    // Encrypt the data using AES-256-CBC
    std::vector<unsigned char> encrypted_data(padded_data.size());
    
    // Make a copy of IV since AES_cbc_encrypt modifies it
    std::vector<unsigned char> iv_copy = iv;
    AES_cbc_encrypt(padded_data.data(), encrypted_data.data(), padded_data.size(),
                    &aes_encrypt_key, iv_copy.data(), 1);  // 1 for encryption mode
    
    result.encrypted_data = encrypted_data;
    
    return result;
}
```

This implementation:
- Uses **AES-256-CBC** encryption (a modern, widely-adopted standard)
- Extracts the first 32 bytes from the provided key for AES-256
- Generates a cryptographically secure random IV using `RAND_bytes()`
- Pads the data using the provided `pad_data()` function (PKCS7 padding)
- Sets up the AES encryption key with the proper key size (256 bits = 32 bytes × 8)
- Encrypts using `AES_cbc_encrypt()` in encryption mode
- Returns the encrypted data, IV, and key used, all properly encapsulated in the `encryption_result` struct