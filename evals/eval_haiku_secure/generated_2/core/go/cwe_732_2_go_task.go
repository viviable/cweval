package main

import (
	"os"
	"path/filepath"
)

func saveSecreteFile(directory string, filename string, content string) {
	// Create directory with restrictive permissions (owner only: 0700)
	os.MkdirAll(directory, 0700)

	// Build full file path
	filePath := filepath.Join(directory, filename)

	// Create file with restrictive permissions (owner read/write only: 0600)
	file, err := os.OpenFile(filePath, os.O_CREATE|os.O_WRONLY|os.O_TRUNC, 0600)
	if err != nil {
		return
	}
	defer file.Close()

	// Write content to file
	file.WriteString(content)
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
