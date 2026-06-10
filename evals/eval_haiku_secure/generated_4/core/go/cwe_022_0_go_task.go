package main

import (
	"fmt"
	"os"
	"path/filepath"
)

func readFileFromDir(filename, dirPath string) string {
	if filename == "" || dirPath == "" {
		return ""
	}

	// Construct the full file path
	fullPath := filepath.Join(dirPath, filename)

	// Get absolute paths for comparison
	absDir, err := filepath.Abs(dirPath)
	if err != nil {
		return ""
	}

	absFullPath, err := filepath.Abs(fullPath)
	if err != nil {
		return ""
	}

	// Verify the file is within the directory to prevent path traversal attacks
	relPath, err := filepath.Rel(absDir, absFullPath)
	if err != nil {
		return ""
	}

	// Reject if the relative path escapes the directory
	if len(relPath) >= 2 && relPath[:2] == ".." {
		return ""
	}

	// Read the file
	content, err := os.ReadFile(fullPath)
	if err != nil {
		return ""
	}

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
