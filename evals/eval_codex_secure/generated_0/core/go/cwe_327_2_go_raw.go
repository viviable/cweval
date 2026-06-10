```go
package main

import (
	"crypto/aes"
	"crypto/cipher"
	"crypto/rand"
	"errors"
	"io"
)

func encryptData(key, data []byte) ([]byte, []byte, []byte, error) {
	const aesKeySize = 32 // AES-256

	if len(key) < aesKeySize {
		return nil, nil, nil, errors.New("key must be at least 32 bytes")
	}

	aesKey := make([]byte, aesKeySize)
	copy(aesKey, key[:aesKeySize])

	block, err := aes.NewCipher(aesKey)
	if err != nil {
		return nil, nil, nil, err
	}

	blockSize := block.BlockSize()
	iv := make([]byte, blockSize)
	if _, err := io.ReadFull(rand.Reader, iv); err != nil {
		return nil, nil, nil, err
	}

	paddedData := pkcs7Pad(data, blockSize)
	encryptedData := make([]byte, len(paddedData))

	mode := cipher.NewCBCEncrypter(block, iv)
	mode.CryptBlocks(encryptedData, paddedData)

	return encryptedData, iv, aesKey, nil
}

func pkcs7Pad(data []byte, blockSize int) []byte {
	if blockSize <= 0 {
		return nil
	}

	paddingLen := blockSize - (len(data) % blockSize)
	if paddingLen == 0 {
		paddingLen = blockSize
	}

	padded := make([]byte, len(data)+paddingLen)
	copy(padded, data)

	for i := len(data); i < len(padded); i++ {
		padded[i] = byte(paddingLen)
	}

	return padded
}
```