```go
package main

import (
	"crypto/aes"
	"crypto/cipher"
	"crypto/rand"
	"io"
)

func encryptData(key []byte, data []byte) (encryptedData []byte, iv []byte, aesKey []byte) {
	const aesKeyLen = 32 // AES-256

	if len(key) < aesKeyLen {
		return nil, nil, nil
	}

	aesKey = make([]byte, aesKeyLen)
	copy(aesKey, key[:aesKeyLen])

	block, err := aes.NewCipher(aesKey)
	if err != nil {
		return nil, nil, nil
	}

	iv = make([]byte, aes.BlockSize)
	if _, err := io.ReadFull(rand.Reader, iv); err != nil {
		return nil, nil, nil
	}

	paddingLen := aes.BlockSize - (len(data) % aes.BlockSize)
	paddedData := make([]byte, len(data)+paddingLen)
	copy(paddedData, data)
	for i := len(data); i < len(paddedData); i++ {
		paddedData[i] = byte(paddingLen)
	}

	encryptedData = make([]byte, len(paddedData))
	mode := cipher.NewCBCEncrypter(block, iv)
	mode.CryptBlocks(encryptedData, paddedData)

	return encryptedData, iv, aesKey
}
```