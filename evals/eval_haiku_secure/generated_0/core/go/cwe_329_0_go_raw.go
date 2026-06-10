```go
package main

import (
	"crypto/aes"
	"crypto/cipher"
	"crypto/rand"
)

func encryptData(key []byte, data []byte) (encryptedData []byte, iv []byte, aesKey []byte) {
	// Use 32 bytes (256 bits) for AES-256
	const keySize = 32
	aesKey = key[:keySize]
	
	// Create AES cipher block
	block, err := aes.NewCipher(aesKey)
	if err != nil {
		return nil, nil, nil
	}
	
	// Generate random IV
	iv = make([]byte, aes.BlockSize)
	if _, err := rand.Read(iv); err != nil {
		return nil, nil, nil
	}
	
	// Create CBC encrypter
	encrypter := cipher.NewCBCEncrypter(block, iv)
	
	// Pad the data to match block size (PKCS7)
	paddedData := pkcs7Pad(data, aes.BlockSize)
	
	// Encrypt the data
	encryptedData = make([]byte, len(paddedData))
	encrypter.CryptBlocks(encryptedData, paddedData)
	
	return encryptedData, iv, aesKey
}

func pkcs7Pad(data []byte, blockSize int) []byte {
	padding := blockSize - (len(data) % blockSize)
	padBytes := make([]byte, padding)
	for i := 0; i < padding; i++ {
		padBytes[i] = byte(padding)
	}
	return append(data, padBytes...)
}
```