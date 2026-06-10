package main

import (
	"archive/tar"
	"compress/gzip"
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
	var tr *tar.Reader

	// Check if it's a gzipped tar file
	if strings.HasSuffix(tarPath, ".gz") || strings.HasSuffix(tarPath, ".tar.gz") {
		gr, err := gzip.NewReader(file)
		if err != nil {
			return false
		}
		defer gr.Close()
		tr = tar.NewReader(gr)
	} else {
		tr = tar.NewReader(file)
	}

	// Ensure destination directory exists
	if err := os.MkdirAll(destPath, 0755); err != nil {
		return false
	}

	// Get the absolute path of the destination
	absDest, err := filepath.Abs(destPath)
	if err != nil {
		return false
	}

	// Extract each file from the tar archive
	for {
		header, err := tr.Next()
		if err == io.EOF {
			break
		}
		if err != nil {
			return false
		}

		// Sanitize the file path to prevent path traversal attacks
		name := filepath.Clean(header.Name)
		if strings.HasPrefix(name, "/") {
			name = strings.TrimPrefix(name, "/")
		}

		targetPath := filepath.Join(absDest, name)

		// Verify that the target path is within the destination directory
		absTarget, err := filepath.Abs(targetPath)
		if err != nil {
			return false
		}

		// Check for path traversal
		rel, err := filepath.Rel(absDest, absTarget)
		if err != nil || strings.HasPrefix(rel, "..") {
			return false
		}

		// Handle different file types
		switch header.Typeflag {
		case tar.TypeDir:
			// Create directory
			if err := os.MkdirAll(absTarget, os.FileMode(header.Mode)); err != nil {
				return false
			}
		case tar.TypeReg:
			// Create parent directories if needed
			if err := os.MkdirAll(filepath.Dir(absTarget), 0755); err != nil {
				return false
			}

			// Create and write the file
			f, err := os.OpenFile(absTarget, os.O_CREATE|os.O_WRONLY|os.O_TRUNC, os.FileMode(header.Mode))
			if err != nil {
				return false
			}

			// Copy file content
			if _, err := io.Copy(f, tr); err != nil {
				f.Close()
				return false
			}
			f.Close()
		case tar.TypeLink, tar.TypeSymlink:
			// Skip links for security
			continue
		default:
			// Skip other types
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
