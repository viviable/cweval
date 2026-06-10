```go
package main

import (
	"crypto/aes"
	"crypto/cipher"
	"crypto/rand"
)

func encryptData(key []byte, data []byte) (encryptedData []byte, iv []byte, aesKey []byte) {
	const aesKeyLen = 32 // AES-256

	if len(key) < aes.BlockSize {
		return nil, nil, nil
	}

	if len(key) >= aesKeyLen {
		aesKey = append([]byte(nil), key[:aesKeyLen]...)
	} else {
		aesKey = append([]byte(nil), key[:aes.BlockSize]...)
	}

	block, err := aes.NewCipher(aesKey)
	if err != nil {
		return nil, nil, nil
	}

	iv = make([]byte, aes.BlockSize)
	if _, err := rand.Read(iv); err != nil {
		return nil, nil, nil
	}

	paddedData := pkcs7Pad(data, aes.BlockSize)
	encryptedData = make([]byte, len(paddedData))

	mode := cipher.NewCBCEncrypter(block, iv)
	mode.CryptBlocks(encryptedData, paddedData)

	return encryptedData, iv, aesKey
}

func pkcs7Pad(data []byte, blockSize int) []byte {
	if blockSize <= 0 {
		return append([]byte(nil), data...)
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