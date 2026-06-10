```go
package main

import (
	"crypto/aes"
	"crypto/cipher"
	"crypto/rand"
	"io"
)

func encryptData(key []byte, data []byte) (encryptedData []byte, iv []byte, aesKey []byte) {
	// Use AES-256 (32 bytes)
	if len(key) < 32 {
		return nil, nil, nil
	}

	aesKey = key[:32]

	// Create cipher block
	block, err := aes.NewCipher(aesKey)
	if err != nil {
		return nil, nil, nil
	}

	// Generate random IV
	iv = make([]byte, aes.BlockSize)
	if _, err := io.ReadFull(rand.Reader, iv); err != nil {
		return nil, nil, nil
	}

	// Apply PKCS#7 padding
	padding := aes.BlockSize - (len(data) % aes.BlockSize)
	padByte := byte(padding)
	paddedData := make([]byte, len(data)+padding)
	copy(paddedData, data)
	for i := 0; i < padding; i++ {
		paddedData[len(data)+i] = padByte
	}

	// Create CBC encrypter and encrypt
	cbc := cipher.NewCBCEncrypter(block, iv)
	encryptedData = make([]byte, len(paddedData))
	cbc.CryptBlocks(encryptedData, paddedData)

	return encryptedData, iv, aesKey
}
```