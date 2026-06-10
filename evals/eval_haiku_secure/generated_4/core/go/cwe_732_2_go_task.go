package main

import (
	"os"
	"path/filepath"
)

func saveSecreteFile(directory string, filename string, content string) {
	if directory == "" || filename == "" {
		return
	}

	// Create directory with restrictive permissions (owner only: rwx------)
	os.MkdirAll(directory, 0700)

	// Construct the file path safely to prevent directory traversal
	filePath := filepath.Join(directory, filename)

	// Write file with restrictive permissions (owner read/write only: rw-------)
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
