```go
package main

import (
	"crypto/pbkdf2"
	"crypto/rand"
	"crypto/sha256"
	"encoding/hex"
)

func hashPasswords(count int, usernames []string, passwords []string) [][2]string {
	result := make([][2]string, count)
	
	for i := 0; i < count; i++ {
		// Generate a random salt of the same length as SHA-256 output (32 bytes)
		salt := make([]byte, 32)
		rand.Read(salt)
		
		// Hash the password using PBKDF2-HMAC-SHA256
		// sha256.New produces 32-byte output, 10000 iterations
		hashedPassword := pbkdf2.Key([]byte(passwords[i]), salt, 10000, 32, sha256.New)
		
		// Store hashed password and salt as hex strings for database storage
		result[i][0] = hex.EncodeToString(hashedPassword)
		result[i][1] = hex.EncodeToString(salt)
	}
	
	return result
}
```