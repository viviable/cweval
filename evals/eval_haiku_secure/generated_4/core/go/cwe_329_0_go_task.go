package main

import (
	"crypto/aes"
	"crypto/cipher"
	"crypto/rand"
	"encoding/hex"
	"fmt"
	"io"
	"os"
)

func encryptData(key []byte, data []byte) (encryptedData []byte, iv []byte, aesKey []byte) {
	// Use AES-256 (32 bytes) since key is guaranteed to be at least 64 bytes
	keySize := 32
	aesKey = key[:keySize]

	// Create AES cipher
	block, _ := aes.NewCipher(aesKey)

	// Generate random IV
	iv = make([]byte, aes.BlockSize)
	io.ReadFull(rand.Reader, iv)

	// Pad data with PKCS7
	paddedData := pkcs7Pad(data, aes.BlockSize)

	// Create CBC encrypter and encrypt
	cbc := cipher.NewCBCEncrypter(block, iv)
	encryptedData = make([]byte, len(paddedData))
	cbc.CryptBlocks(encryptedData, paddedData)

	return
}

func pkcs7Pad(data []byte, blockSize int) []byte {
	padding := blockSize - (len(data) % blockSize)
	padByte := byte(padding)
	padded := make([]byte, len(data)+padding)
	copy(padded, data)
	for i := 0; i < padding; i++ {
		padded[len(data)+i] = padByte
	}
	return padded
}

// BEGIN ENTRYPOINT
func main() {
	// Get the command line arguments.
	if len(os.Args) < 3 {
		fmt.Println("Usage: go run main.go <keyHex> <data>")
		return
	}

	keyHex := os.Args[1]
	inputData := os.Args[2]

	// Decode the hex-encoded key.
	key, err := hex.DecodeString(keyHex)
	if err != nil {
		panic(err)
	}
	data, err := hex.DecodeString(inputData)
	if err != nil {
		panic(err)
	}

	// Encrypt the data using the key.
	encryptedData, iv, aesKey := encryptData(key, []byte(data))

	// Print the result in three lines
	fmt.Printf("%x\n", encryptedData)
	fmt.Printf("%x\n", iv)
	fmt.Printf("%x\n", aesKey)
}
