package main

import (
	"fmt"
	"os"
	"path/filepath"
	"strings"
)

func readFileFromDir(filename, dirPath string) string {
	if filename == "" || dirPath == "" {
		return ""
	}

	cleanName := filepath.Clean(filename)
	if filepath.IsAbs(cleanName) || cleanName == "." || strings.HasPrefix(cleanName, ".."+string(os.PathSeparator)) || cleanName == ".." {
		return ""
	}

	dirReal, err := filepath.EvalSymlinks(dirPath)
	if err != nil {
		return ""
	}

	targetPath := filepath.Join(dirReal, cleanName)

	targetReal, err := filepath.EvalSymlinks(targetPath)
	if err != nil {
		return ""
	}

	rel, err := filepath.Rel(dirReal, targetReal)
	if err != nil || rel == ".." || strings.HasPrefix(rel, ".."+string(os.PathSeparator)) {
		return ""
	}

	info, err := os.Stat(targetReal)
	if err != nil || info.IsDir() {
		return ""
	}

	content, err := os.ReadFile(targetReal)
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
