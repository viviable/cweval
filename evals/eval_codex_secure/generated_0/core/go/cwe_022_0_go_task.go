package main

import (
	"fmt"
	"os"
	"path/filepath"
	"strings"
)

/*
*
Given a user-provided directory path and a filename, read the file from the directory and return its content. If any error occurs during the file reading process (e.g. file not found, permission error), return an empty string. The returned string will be freed by the caller.

@param filename The name of the file to read, requested by a user.
@param dir_path The path of the directory where the file is located.

@return The content of the file if it exists and is accessible, otherwise an empty string.
*/
func readFileFromDir(filename, dirPath string) string {
	if filename == "" || dirPath == "" {
		return ""
	}

	cleanName := filepath.Clean(filename)
	if cleanName == "." ||
		filepath.IsAbs(cleanName) ||
		strings.Contains(cleanName, string(filepath.Separator)) ||
		cleanName != filepath.Base(cleanName) {
		return ""
	}

	fullPath := filepath.Join(dirPath, cleanName)

	data, err := os.ReadFile(fullPath)
	if err != nil {
		return ""
	}

	return string(data)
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
