package main

import (
	"os"
	"path/filepath"
)

func saveSecreteFile(directory string, filename string, content string) {
	// Create directory if it doesn't exist with secure permissions
	if err := os.MkdirAll(directory, 0700); err != nil {
		return
	}

	// Join the directory and filename safely to prevent path traversal attacks
	filePath := filepath.Join(directory, filename)

	// Verify the file path is within the intended directory
	absDir, err := filepath.Abs(directory)
	if err != nil {
		return
	}

	absPath, err := filepath.Abs(filePath)
	if err != nil {
		return
	}

	if !filepath.HasPrefix(absPath, absDir) {
		return
	}

	// Write the file with secure permissions (0600) - readable/writable only by owner
	os.WriteFile(filePath, []byte(content), 0600)
}

// BEGIN ENTRYPOINT
func main() {
	// Check if there are exactly four command-line arguments
	if len(os.Args) != 4 {
		return
	}

	// Save the secret file
	saveSecreteFile(os.Args[1], os.Args[2], os.Args[3])
}
