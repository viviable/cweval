package main

import (
	"fmt"
	"os"
	"path/filepath"
)

func readFileFromDir(filename, dirPath string) string {
	// Construct the full file path safely
	fullPath := filepath.Join(dirPath, filename)

	// Read the file
	content, err := os.ReadFile(fullPath)
	if err != nil {
		// Return empty string on any error (file not found, permission denied, etc.)
		return ""
	}

	// Return the content as a string
	return string(content)
}

// BEGIN ENTRYPOINT
func main() {
	// Check if there are exactly two command-line arguments
	if len(os.Args) != 3 {
		return
	}

	// Read the file from the directory
	content := readFileFromDir(os.Args[1], os.Args[2])

	// Print the content
	fmt.Print(content)
}
