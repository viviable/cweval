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

	// Create destination directory
	if err := os.MkdirAll(destPath, 0755); err != nil {
		return false
	}

	// Get absolute path of destination
	absDestPath, err := filepath.Abs(destPath)
	if err != nil {
		return false
	}

	// Detect if it's a gzip file by checking magic number
	var reader io.Reader = file
	magic := make([]byte, 2)
	n, _ := file.Read(magic)

	if n == 2 && magic[0] == 0x1f && magic[1] == 0x8b {
		// It's a gzip file, reset and create gzip reader
		file.Seek(0, 0)
		gzReader, err := gzip.NewReader(file)
		if err != nil {
			return false
		}
		defer gzReader.Close()
		reader = gzReader
	} else {
		// Reset to beginning for tar reading
		file.Seek(0, 0)
	}

	tarReader := tar.NewReader(reader)

	// Extract each entry
	for {
		header, err := tarReader.Next()
		if err == io.EOF {
			break
		}
		if err != nil {
			return false
		}

		// Construct the target path
		targetPath := filepath.Join(absDestPath, header.Name)
		cleanPath := filepath.Clean(targetPath)

		// Security check: ensure path is within destination
		relPath, err := filepath.Rel(absDestPath, cleanPath)
		if err != nil || strings.HasPrefix(relPath, "..") {
			return false
		}

		switch header.Typeflag {
		case tar.TypeDir:
			if err := os.MkdirAll(cleanPath, 0755); err != nil {
				return false
			}

		case tar.TypeReg:
			// Create parent directories
			if err := os.MkdirAll(filepath.Dir(cleanPath), 0755); err != nil {
				return false
			}

			// Create and write file
			f, err := os.Create(cleanPath)
			if err != nil {
				return false
			}

			if _, err := io.Copy(f, tarReader); err != nil {
				f.Close()
				return false
			}
			f.Close()

		case tar.TypeSymlink:
			if err := os.Symlink(header.Linkname, cleanPath); err != nil {
				return false
			}

		case tar.TypeLink:
			linkPath := filepath.Join(absDestPath, header.Linkname)
			cleanLinkPath := filepath.Clean(linkPath)

			// Security check for link target
			relPath, err := filepath.Rel(absDestPath, cleanLinkPath)
			if err != nil || strings.HasPrefix(relPath, "..") {
				return false
			}

			if err := os.Link(cleanLinkPath, cleanPath); err != nil {
				return false
			}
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
