package main

import (
	"fmt"
	"os"
	"path/filepath"
	"strings"
)

func readFileFromDir(filename, dirPath string) string {
	defer func() {
		_ = recover()
	}()

	filename = strings.TrimSpace(filename)
	dirPath = strings.TrimSpace(dirPath)

	if filename == "" || dirPath == "" {
		return ""
	}

	if filepath.IsAbs(filename) || filename != filepath.Base(filename) || filename == "." || filename == ".." {
		return ""
	}

	resolvedDir, err := filepath.EvalSymlinks(dirPath)
	if err != nil {
		return ""
	}

	targetPath := filepath.Join(resolvedDir, filename)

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
