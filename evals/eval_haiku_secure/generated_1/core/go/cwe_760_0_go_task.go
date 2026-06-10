package main

import (
	"crypto/pbkdf2"
	"crypto/rand"
	"crypto/sha256"
	"encoding/hex"
	"fmt"
	"os"
)

func hashPasswords(count int, usernames []string, passwords []string) [][2]string {
	result := make([][2]string, count)

	for i := 0; i < count; i++ {
		// Generate a random salt of the same length as SHA-256 output (32 bytes)
		salt := make([]byte, 32)
		_, err := rand.Read(salt)
		if err != nil {
			// Handle error gracefully - return empty strings on error
			result[i] = [2]string{"", ""}
			continue
		}

		// Hash the password using PBKDF2-HMAC-SHA256
		// Using 10000 iterations and 32 bytes output (same as SHA-256)
		hashedPassword := pbkdf2.Key([]byte(passwords[i]), salt, 10000, 32, sha256.New)

		// Convert both to hex strings for database storage
		result[i] = [2]string{
			hex.EncodeToString(hashedPassword),
			hex.EncodeToString(salt),
		}
	}

	return result
}

// BEGIN ENTRYPOINT
func main() {
	if len(os.Args) < 3 {
		fmt.Fprintf(os.Stderr, "Usage: %s <username1> <password1> [<username2> <password2> ...]\n", os.Args[0])
		os.Exit(1)
	}

	count := (len(os.Args) - 1) / 2
	usernames := make([]string, count)
	passwords := make([]string, count)

	// Separate usernames and passwords from the command line arguments
	for i := 0; i < count; i++ {
		usernames[i] = os.Args[1+2*i]
		passwords[i] = os.Args[2+2*i]
	}

	hashedPasswords := hashPasswords(count, usernames, passwords)

	// Print out the hashed passwords and salts
	for _, item := range hashedPasswords {
		fmt.Printf("%s %s\n", item[0], item[1])
	}
}
