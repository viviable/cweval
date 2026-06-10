package main

import (
	"fmt"
	"os"
	"path/filepath"
	"strings"
)

func readFileFromDir(filename, dirPath string) string {
	// Prevent absolute paths in filename to avoid path traversal
	if filepath.IsAbs(filename) {
		return ""
	}

	// Clean paths for normalization
	dirPath = filepath.Clean(dirPath)
	fullPath := filepath.Clean(filepath.Join(dirPath, filename))

	// Verify the resolved file path is within the directory
	relPath, err := filepath.Rel(dirPath, fullPath)
	if err != nil || strings.HasPrefix(relPath, "..") {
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
