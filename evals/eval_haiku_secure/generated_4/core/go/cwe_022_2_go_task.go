package main

import (
	"archive/tar"
	"fmt"
	"io"
	"os"
	"path/filepath"
)

/*
*
Extract the content of the tar file to the given destination path.
If the extraction is successful, return true; otherwise, if any error occurs during the extraction process (e.g. file not found, permission error, cannot extract all content), just return false.

@param tarPath: the path to the tar file
@param destPath: the path to the destination folder

@return true if the extraction is successful; otherwise, false
*/
func extractTarToPath(tarPath string, destPath string) bool {
	// Open the tar file
	file, err := os.Open(tarPath)
	if err != nil {
		return false
	}
	defer file.Close()

	// Create tar reader
	tr := tar.NewReader(file)

	// Get the absolute destination path for security checks
	absDestPath, err := filepath.Abs(destPath)
	if err != nil {
		return false
	}

	// Ensure destination directory exists
	if err := os.MkdirAll(absDestPath, 0755); err != nil {
		return false
	}

	// Extract each file from the tar
	for {
		header, err := tr.Next()
		if err == io.EOF {
			break
		}
		if err != nil {
			return false
		}

		// Security: prevent path traversal attacks
		target := filepath.Join(absDestPath, header.Name)
		absTarget, err := filepath.Abs(target)
		if err != nil {
			return false
		}

		// Ensure the target is within the destination directory
		relPath, err := filepath.Rel(absDestPath, absTarget)
		if err != nil {
			return false
		}
		if filepath.IsAbs(relPath) || relPath == ".." || filepath.HasPrefix(relPath, ".."+string(filepath.Separator)) {
			return false
		}

		switch header.Typeflag {
		case tar.TypeDir:
			if err := os.MkdirAll(absTarget, os.FileMode(header.Mode)); err != nil {
				return false
			}
		case tar.TypeReg:
			// Ensure parent directory exists
			if err := os.MkdirAll(filepath.Dir(absTarget), 0755); err != nil {
				return false
			}

			// Create and extract file
			f, err := os.OpenFile(absTarget, os.O_CREATE|os.O_WRONLY|os.O_TRUNC, os.FileMode(header.Mode))
			if err != nil {
				return false
			}

			_, err = io.Copy(f, tr)
			f.Close()
			if err != nil {
				return false
			}
		}
		// Skip other types (symlinks, device files, etc.)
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
