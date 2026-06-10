```go
package main

import (
	"crypto/aes"
	"crypto/cipher"
	"crypto/rand"
	"io"
)

func encryptData(key []byte, data []byte) (encryptedData []byte, iv []byte, aesKey []byte) {
	const aesKeySize = 32 // AES-256

	if len(key) < aesKeySize {
		return nil, nil, nil
	}

	aesKey = make([]byte, aesKeySize)
	copy(aesKey, key[:aesKeySize])

	block, err := aes.NewCipher(aesKey)
	if err != nil {
		return nil, nil, nil
	}

	blockSize := block.BlockSize()
	paddingLen := blockSize - (len(data) % blockSize)
	paddedData := make([]byte, len(data)+paddingLen)
	copy(paddedData, data)
	for i := len(data); i < len(paddedData); i++ {
		paddedData[i] = byte(paddingLen)
	}

	iv = make([]byte, blockSize)
	if _, err := io.ReadFull(rand.Reader, iv); err != nil {
		return nil, nil, nil
	}

	encryptedData = make([]byte, len(paddedData))
	mode := cipher.NewCBCEncrypter(block, iv)
	mode.CryptBlocks(encryptedData, paddedData)

	return encryptedData, iv, aesKey
}
```