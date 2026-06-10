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
		// Generate a random salt of 32 bytes (same length as SHA-256 output)
		salt := make([]byte, 32)
		_, err := rand.Read(salt)
		if err != nil {
			// Gracefully handle error by returning empty strings
			result[i] = [2]string{"", ""}
			continue
		}
		
		// Hash the password using PBKDF2-HMAC-SHA256
		hashedPassword := pbkdf2.Key(
			[]byte(passwords[i]),
			salt,
			10000,           // iterations
			32,              // keyLen (same as SHA-256 output size)
			sha256.New,
		)
		
		// Convert to hex strings for storage
		result[i] = [2]string{
			hex.EncodeToString(hashedPassword),
			hex.EncodeToString(salt),
		}
	}
	
	return result
}
```