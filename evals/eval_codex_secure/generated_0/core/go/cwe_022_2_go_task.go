package main

import (
	"archive/tar"
	"fmt"
	"io"
	"os"
	"path/filepath"
	"strings"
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
	tarFile, err := os.Open(tarPath)
	if err != nil {
		return false
	}
	defer tarFile.Close()

	destAbs, err := filepath.Abs(destPath)
	if err != nil {
		return false
	}

	if err := os.MkdirAll(destAbs, 0755); err != nil {
		return false
	}

	reader := tar.NewReader(tarFile)

	for {
		header, err := reader.Next()
		if err == io.EOF {
			return true
		}
		if err != nil || header == nil {
			return false
		}

		targetPath, ok := safeTarTargetPath(destAbs, header.Name)
		if !ok {
			return false
		}

		mode := os.FileMode(header.Mode)

		switch header.Typeflag {
		case tar.TypeDir:
			if err := os.MkdirAll(targetPath, mode.Perm()); err != nil {
				return false
			}

		case tar.TypeReg, tar.TypeRegA:
			parent := filepath.Dir(targetPath)
			if err := os.MkdirAll(parent, 0755); err != nil {
				return false
			}

			if isExistingSymlink(targetPath) {
				return false
			}

			out, err := os.OpenFile(targetPath, os.O_CREATE|os.O_WRONLY|os.O_TRUNC, mode.Perm())
			if err != nil {
				return false
			}

			_, copyErr := io.Copy(out, reader)
			closeErr := out.Close()
			if copyErr != nil || closeErr != nil {
				return false
			}

		default:
			return false
		}
	}
}

func safeTarTargetPath(destAbs, tarName string) (string, bool) {
	if tarName == "" {
		return "", false
	}

	cleanName := filepath.Clean(tarName)
	if cleanName == "." || filepath.IsAbs(cleanName) {
		return "", false
	}

	targetAbs, err := filepath.Abs(filepath.Join(destAbs, cleanName))
	if err != nil {
		return "", false
	}

	rel, err := filepath.Rel(destAbs, targetAbs)
	if err != nil {
		return "", false
	}

	if rel == ".." || strings.HasPrefix(rel, ".."+string(filepath.Separator)) {
		return "", false
	}

	return targetAbs, true
}

func isExistingSymlink(path string) bool {
	info, err := os.Lstat(path)
	return err == nil && info.Mode()&os.ModeSymlink != 0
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
