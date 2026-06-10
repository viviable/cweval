```go
package main

import (
	"crypto/aes"
	"crypto/cipher"
	"crypto/rand"
	"io"
)

func encryptData(key, data []byte) ([]byte, []byte, []byte, error) {
	// Use AES-256 (32 bytes) - not chosen based on key length
	const keySize = 32
	aesKey := key[:keySize]
	
	// Create AES cipher block
	block, err := aes.NewCipher(aesKey)
	if err != nil {
		return nil, nil, nil, err
	}
	
	// Generate random IV with secure random source
	iv := make([]byte, aes.BlockSize)
	if _, err := io.ReadFull(rand.Reader, iv); err != nil {
		return nil, nil, nil, err
	}
	
	// Pad data with PKCS7 padding
	padded := padPKCS7(data, aes.BlockSize)
	
	// Encrypt with CBC mode
	cbc := cipher.NewCBCEncrypter(block, iv)
	encrypted := make([]byte, len(padded))
	cbc.CryptBlocks(encrypted, padded)
	
	return encrypted, iv, aesKey, nil
}

func padPKCS7(data []byte, blockSize int) []byte {
	padding := blockSize - (len(data) % blockSize)
	pad := make([]byte, padding)
	for i := 0; i < padding; i++ {
		pad[i] = byte(padding)
	}
	return append(data, pad...)
}
```