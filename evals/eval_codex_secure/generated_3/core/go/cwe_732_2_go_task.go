package main

import (
	"os"
	"path/filepath"
	"strings"
)

func saveSecreteFile(directory string, filename string, content string) {
	if strings.TrimSpace(directory) == "" || filename == "" {
		return
	}

	if filepath.IsAbs(filename) || filename != filepath.Base(filename) || filename == "." || filename == ".." {
		return
	}

	cleanDir := filepath.Clean(directory)

	if err := os.MkdirAll(cleanDir, 0700); err != nil {
		return
	}

	info, err := os.Stat(cleanDir)
	if err != nil || !info.IsDir() {
		return
	}

	tmpFile, err := os.CreateTemp(cleanDir, "."+filename+".tmp-*")
	if err != nil {
		return
	}

	tmpName := tmpFile.Name()
	committed := false
	defer func() {
		if !committed {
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

	targetPath := filepath.Join(cleanDir, filename)
	if err := os.Rename(tmpName, targetPath); err != nil {
		return
	}

	_ = os.Chmod(targetPath, 0600)
	committed = true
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
