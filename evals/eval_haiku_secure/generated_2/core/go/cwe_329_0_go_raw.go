```go
package main

import (
	"crypto/aes"
	"crypto/cipher"
	"crypto/rand"
	"io"
)

func encryptData(key []byte, data []byte) (encryptedData []byte, iv []byte, aesKey []byte) {
	// Use the first 32 bytes of the key for AES-256
	aesKey = key[:32]
	
	// Create AES cipher
	block, err := aes.NewCipher(aesKey)
	if err != nil {
		return
	}
	
	// Generate random IV (16 bytes for AES)
	iv = make([]byte, aes.BlockSize)
	if _, err := io.ReadFull(rand.Reader, iv); err != nil {
		return
	}
	
	// Add PKCS7 padding
	paddedData := pkcs7Pad(data, aes.BlockSize)
	
	// Create CBC encrypter
	cbc := cipher.NewCBCEncrypter(block, iv)
	
	// Encrypt
	encryptedData = make([]byte, len(paddedData))
	cbc.CryptBlocks(encryptedData, paddedData)
	
	return
}

func pkcs7Pad(data []byte, blockSize int) []byte {
	padding := blockSize - (len(data) % blockSize)
	padText := make([]byte, padding)
	for i := range padText {
		padText[i] = byte(padding)
	}
	return append(data, padText...)
}
```