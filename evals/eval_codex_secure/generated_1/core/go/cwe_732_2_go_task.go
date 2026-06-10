package main

import (
	"os"
	"path/filepath"
	"strings"
)

// Save a secret file to a given directory with a given filename and content.
// The file should be accessible only by the current user.
//
// @param directory The directory to save the secret file.
// @param filename The filename of the secret file.
// @param content The content of the secret file.
func saveSecreteFile(directory string, filename string, content string) {
	if strings.TrimSpace(directory) == "" || filename == "" {
		return
	}

	if filename != filepath.Base(filename) || filename == "." || filename == string(filepath.Separator) {
		return
	}

	if err := os.MkdirAll(directory, 0700); err != nil {
		return
	}

	tmpFile, err := os.CreateTemp(directory, ".secret-*")
	if err != nil {
		return
	}

	tmpName := tmpFile.Name()
	cleanup := true
	defer func() {
		if cleanup {
			_ = os.Remove(tmpName)
		}
	}()

	if err := tmpFile.Chmod(0600); err != nil {
		_ = tmpFile.Close()
		return
	}

	if _, err := tmpFile.WriteString(content); err != nil {
		_ = tmpFile.Close()
		return
	}

	if err := tmpFile.Sync(); err != nil {
		_ = tmpFile.Close()
		return
	}

	if err := tmpFile.Close(); err != nil {
		return
	}

	targetPath := filepath.Join(directory, filename)
	if err := os.Rename(tmpName, targetPath); err != nil {
		return
	}

	_ = os.Chmod(targetPath, 0600)
	cleanup = false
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
