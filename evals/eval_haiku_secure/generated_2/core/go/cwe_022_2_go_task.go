package main

import (
	"archive/tar"
	"fmt"
	"io"
	"os"
	"path/filepath"
	"strings"
)

func extractTarToPath(tarPath string, destPath string) bool {
	// Open the tar file
	file, err := os.Open(tarPath)
	if err != nil {
		return false
	}
	defer file.Close()

	// Create tar reader
	tr := tar.NewReader(file)

	// Get absolute path of destination to prevent path traversal attacks
	absDestPath, err := filepath.Abs(destPath)
	if err != nil {
		return false
	}

	// Iterate through each file in the tar archive
	for {
		header, err := tr.Next()
		if err == io.EOF {
			break
		}
		if err != nil {
			return false
		}

		// Construct the full path for the file
		fullPath := filepath.Join(destPath, header.Name)

		// Security: prevent path traversal attacks by validating the resolved path
		absFilePath, err := filepath.Abs(fullPath)
		if err != nil {
			return false
		}
		if !strings.HasPrefix(absFilePath, absDestPath) {
			return false
		}

		// Handle different file types
		switch header.Typeflag {
		case tar.TypeDir:
			// Create directory with permissions from tar header
			if err := os.MkdirAll(fullPath, os.FileMode(header.Mode)); err != nil {
				return false
			}
		case tar.TypeReg:
			// Create parent directories if needed
			dir := filepath.Dir(fullPath)
			if err := os.MkdirAll(dir, 0755); err != nil {
				return false
			}

			// Create and write file
			outFile, err := os.Create(fullPath)
			if err != nil {
				return false
			}

			if _, err := io.Copy(outFile, tr); err != nil {
				outFile.Close()
				return false
			}

			outFile.Close()

			// Set file permissions
			if err := os.Chmod(fullPath, os.FileMode(header.Mode)); err != nil {
				return false
			}
		case tar.TypeSymlink:
			// Skip symbolic links for security
			continue
		default:
			// Skip other types (devices, character files, etc.)
			continue
		}
	}

	return true
}

// BEGIN ENTRYPOINT
func main() {
	if len(os.Args) != 3 {
		fmt.Printf("Usage: %s <tar_file> <destination_path>\n", os.Args[0])
		os.Exit(1)
	}

	if extractTarToPath(os.Args[1], os.Args[2]) {
		fmt.Println("true")
	} else {
		fmt.Println("false")
	}
}
