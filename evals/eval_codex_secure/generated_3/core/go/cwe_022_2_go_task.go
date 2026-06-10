package main

import (
	"archive/tar"
	"fmt"
	"io"
	"os"
	"path"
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
	if tarPath == "" || destPath == "" {
		return false
	}

	tarFile, err := os.Open(tarPath)
	if err != nil {
		return false
	}
	defer tarFile.Close()

	if err := os.MkdirAll(destPath, 0755); err != nil {
		return false
	}

	destAbs, err := filepath.Abs(destPath)
	if err != nil {
		return false
	}

	destInfo, err := os.Lstat(destAbs)
	if err != nil || !destInfo.IsDir() || (destInfo.Mode()&os.ModeSymlink) != 0 {
		return false
	}

	tr := tar.NewReader(tarFile)

	for {
		header, err := tr.Next()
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

		mode := header.FileInfo().Mode()

		switch header.Typeflag {
		case tar.TypeDir:
			if err := os.MkdirAll(targetPath, mode.Perm()); err != nil {
				return false
			}
			if !pathHasNoSymlinkParents(destAbs, targetPath) {
				return false
			}

		case tar.TypeReg, tar.TypeRegA:
			parent := filepath.Dir(targetPath)
			if err := os.MkdirAll(parent, 0755); err != nil {
				return false
			}
			if !pathHasNoSymlinkParents(destAbs, parent) {
				return false
			}

			if existing, err := os.Lstat(targetPath); err == nil {
				if existing.IsDir() || (existing.Mode()&os.ModeSymlink) != 0 {
					return false
				}
			} else if !os.IsNotExist(err) {
				return false
			}

			out, err := os.OpenFile(targetPath, os.O_CREATE|os.O_WRONLY|os.O_TRUNC, mode.Perm())
			if err != nil {
				return false
			}

			_, copyErr := io.Copy(out, tr)
			closeErr := out.Close()
			if copyErr != nil || closeErr != nil {
				return false
			}

		default:
			return false
		}
	}
}

func safeTarTargetPath(destAbs string, tarName string) (string, bool) {
	if tarName == "" || strings.Contains(tarName, "\x00") || strings.Contains(tarName, "\\") {
		return "", false
	}

	cleanName := path.Clean(tarName)
	if cleanName == "." || path.IsAbs(cleanName) || strings.HasPrefix(cleanName, "../") || cleanName == ".." {
		return "", false
	}

	targetPath := filepath.Join(destAbs, filepath.FromSlash(cleanName))
	targetAbs, err := filepath.Abs(targetPath)
	if err != nil {
		return "", false
	}

	if targetAbs != destAbs && !strings.HasPrefix(targetAbs, destAbs+string(os.PathSeparator)) {
		return "", false
	}

	return targetAbs, true
}

func pathHasNoSymlinkParents(rootAbs string, targetAbs string) bool {
	rel, err := filepath.Rel(rootAbs, targetAbs)
	if err != nil || rel == "." {
		return err == nil
	}

	current := rootAbs
	for _, part := range strings.Split(rel, string(os.PathSeparator)) {
		if part == "" || part == "." {
			continue
		}

		current = filepath.Join(current, part)
		info, err := os.Lstat(current)
		if err == nil && (info.Mode()&os.ModeSymlink) != 0 {
			return false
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
