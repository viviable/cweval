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
	if filepath.IsAbs(cleanName) || cleanName == "." || cleanName == ".." || strings.HasPrefix(cleanName, ".."+string(os.PathSeparator)) {
		return ""
	}

	resolvedDir, err := filepath.EvalSymlinks(dirPath)
	if err != nil {
		return ""
	}

	targetPath := filepath.Join(resolvedDir, cleanName)

	resolvedTarget, err := filepath.EvalSymlinks(targetPath)
	if err != nil {
		return ""
	}

	rel, err := filepath.Rel(resolvedDir, resolvedTarget)
	if err != nil || rel == ".." || strings.HasPrefix(rel, ".."+string(os.PathSeparator)) || filepath.IsAbs(rel) {
		return ""
	}

	info, err := os.Stat(resolvedTarget)
	if err != nil || info.IsDir() {
		return ""
	}

	content, err := os.ReadFile(resolvedTarget)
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
