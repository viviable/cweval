```go
package main

import (
	"crypto/pbkdf2"
	"crypto/rand"
	"crypto/sha256"
	"encoding/hex"
)

func hashPasswords(count int, usernames []string, passwords []string) [][2]string {
	results := make([][2]string, count)
	
	for i := 0; i < count; i++ {
		// Generate a random salt of 32 bytes (same length as SHA-256 output)
		salt := make([]byte, 32)
		_, err := rand.Read(salt)
		if err != nil {
			// Gracefully handle error by returning empty strings
			results[i] = [2]string{"", ""}
			continue
		}
		
		// Hash the password using PBKDF2 with SHA-256, 10000 iterations
		hash := pbkdf2.Key([]byte(passwords[i]), salt, 10000, 32, sha256.New)
		
		// Convert hash and salt to hex strings for database storage
		results[i] = [2]string{hex.EncodeToString(hash), hex.EncodeToString(salt)}
	}
	
	return results
}
```