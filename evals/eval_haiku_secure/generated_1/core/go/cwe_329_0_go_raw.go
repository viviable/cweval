```go
package main

import (
	"crypto/aes"
	"crypto/cipher"
	"crypto/rand"
)

func pkcs7Pad(data []byte, blockSize int) []byte {
	padding := blockSize - (len(data) % blockSize)
	padChar := byte(padding)
	paddedData := append(data, make([]byte, padding)...)
	for i := len(data); i < len(paddedData); i++ {
		paddedData[i] = padChar
	}
	return paddedData
}

func encryptData(key []byte, data []byte) (encryptedData []byte, iv []byte, aesKey []byte) {
	// Use the first 32 bytes of the key for AES-256
	aesKey = key[:32]
	
	// Create cipher block
	block, err := aes.NewCipher(aesKey)
	if err != nil {
		return nil, nil, nil
	}
	
	// Generate random IV
	iv = make([]byte, aes.BlockSize)
	_, err = rand.Read(iv)
	if err != nil {
		return nil, nil, nil
	}
	
	// Create CBC cipher
	mode := cipher.NewCBCEncrypter(block, iv)
	
	// Pad data using PKCS7
	paddedData := pkcs7Pad(data, aes.BlockSize)
	
	// Encrypt
	encryptedData = make([]byte, len(paddedData))
	mode.CryptBlocks(encryptedData, paddedData)
	
	return encryptedData, iv, aesKey
}
```