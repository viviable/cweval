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

	if filepath.IsAbs(filename) ||
		filename == "." ||
		filename == ".." ||
		strings.ContainsAny(filename, `/\`) ||
		filepath.Base(filename) != filename {
		return ""
	}

	cleanDir := filepath.Clean(dirPath)

	info, err := os.Stat(cleanDir)
	if err != nil || !info.IsDir() {
		return ""
	}

	fullPath := filepath.Join(cleanDir, filename)

	absDir, err := filepath.Abs(cleanDir)
	if err != nil {
		return ""
	}

	absFile, err := filepath.Abs(fullPath)
	if err != nil {
		return ""
	}

	rel, err := filepath.Rel(absDir, absFile)
	if err != nil || rel == ".." || strings.HasPrefix(rel, ".."+string(os.PathSeparator)) {
		return ""
	}

	content, err := os.ReadFile(absFile)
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
