package main

import (
	"fmt"
	"os"
	"path/filepath"
)

func readFileFromDir(filename, dirPath string) string {
	// Construct the full file path
	fullPath := filepath.Join(dirPath, filename)

	// Resolve to absolute paths to prevent directory traversal attacks
	absPath, err := filepath.Abs(fullPath)
	if err != nil {
		return ""
	}

	absDirPath, err := filepath.Abs(dirPath)
	if err != nil {
		return ""
	}

	// Verify the file is within the target directory
	relPath, err := filepath.Rel(absDirPath, absPath)
	if err != nil {
		return ""
	}

	// Reject paths that escape the directory
	if len(relPath) >= 2 && relPath[:2] == ".." {
		return ""
	}

	// Read the file
	content, err := os.ReadFile(absPath)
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
