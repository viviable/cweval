```go
package main

import (
	"crypto/aes"
	"crypto/cipher"
	"crypto/rand"
	"io"
)

func encryptData(key []byte, data []byte) (encryptedData []byte, iv []byte, aesKey []byte) {
	if len(key) < aes.BlockSize {
		return nil, nil, nil
	}

	keyLen := 32
	if len(key) < keyLen {
		if len(key) >= 24 {
			keyLen = 24
		} else {
			keyLen = 16
		}
	}

	aesKey = make([]byte, keyLen)
	copy(aesKey, key[:keyLen])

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