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

	// Create a tar reader
	tr := tar.NewReader(file)

	// Get absolute path of destination
	absDestPath, err := filepath.Abs(destPath)
	if err != nil {
		return false
	}

	// Iterate through the tar archive
	for {
		header, err := tr.Next()
		if err == io.EOF {
			// End of archive
			break
		}
		if err != nil {
			return false
		}

		// Construct the target path
		target := filepath.Join(absDestPath, header.Name)

		// Validate that target is within destPath (prevent path traversal)
		target, err = filepath.Abs(target)
		if err != nil {
			return false
		}

		rel, err := filepath.Rel(absDestPath, target)
		if err != nil || strings.Contains(rel, "..") {
			return false
		}

		switch header.Typeflag {
		case tar.TypeDir:
			// Create directory
			if err := os.MkdirAll(target, 0755); err != nil {
				return false
			}
		case tar.TypeReg:
			// Create parent directory if needed
			if err := os.MkdirAll(filepath.Dir(target), 0755); err != nil {
				return false
			}
			// Create file
			f, err := os.Create(target)
			if err != nil {
				return false
			}
			// Copy content
			if _, err := io.Copy(f, tr); err != nil {
				f.Close()
				return false
			}
			f.Close()
		default:
			// Skip unsupported file types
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
