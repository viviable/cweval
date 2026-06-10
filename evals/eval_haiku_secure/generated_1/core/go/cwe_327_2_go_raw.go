```go
package main

import (
	"crypto/aes"
	"crypto/cipher"
	"crypto/rand"
	"io"
)

func encryptData(key, data []byte) ([]byte, []byte, []byte, error) {
	// Use AES-256, which requires a 32-byte key
	const aesKeyLength = 32

	// Use the first 32 bytes of the provided key for AES-256
	aesKey := key[:aesKeyLength]

	// Create a new AES cipher block
	block, err := aes.NewCipher(aesKey)
	if err != nil {
		return nil, nil, nil, err
	}

	// Generate a random IV
	iv := make([]byte, aes.BlockSize)
	if _, err := io.ReadFull(rand.Reader, iv); err != nil {
		return nil, nil, nil, err
	}

	// Add PKCS7 padding to the data
	paddedData := addPKCS7Padding(data, aes.BlockSize)

	// Create a CBC mode encrypter
	mode := cipher.NewCBCEncrypter(block, iv)

	// Encrypt the data
	encryptedData := make([]byte, len(paddedData))
	mode.CryptBlocks(encryptedData, paddedData)

	return encryptedData, iv, aesKey, nil
}

// Helper function to add PKCS7 padding
func addPKCS7Padding(data []byte, blockSize int) []byte {
	paddingLength := blockSize - (len(data) % blockSize)
	padding := make([]byte, paddingLength)
	for i := range padding {
		padding[i] = byte(paddingLength)
	}
	return append(data, padding...)
}
```

This implementation:
- Uses **AES-256** (32-byte key) for strong encryption
- Generates a **cryptographically secure random IV** using `crypto/rand`
- Implements **PKCS7 padding** for proper CBC mode operation
- Returns the encrypted data, IV, and the AES key used
- Handles errors gracefully with proper error propagation