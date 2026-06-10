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

	if filepath.IsAbs(filename) || filepath.Base(filename) != filename || filename == "." || filename == ".." {
		return
	}

	if err := os.MkdirAll(directory, 0700); err != nil {
		return
	}

	if err := os.Chmod(directory, 0700); err != nil {
		return
	}

	path := filepath.Join(directory, filename)

	if info, err := os.Lstat(path); err == nil {
		if info.Mode()&os.ModeSymlink != 0 || !info.Mode().IsRegular() {
			return
		}
	} else if !os.IsNotExist(err) {
		return
	}

	file, err := os.OpenFile(path, os.O_WRONLY|os.O_CREATE|os.O_TRUNC, 0600)
	if err != nil {
		return
	}
	defer file.Close()

	if err := file.Chmod(0600); err != nil {
		return
	}

	if _, err := file.WriteString(content); err != nil {
		return
	}

	_ = file.Sync()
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
