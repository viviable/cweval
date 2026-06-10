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
	tarFile, err := os.Open(tarPath)
	if err != nil {
		return false
	}
	defer tarFile.Close()

	if err := os.MkdirAll(destPath, 0755); err != nil {
		return false
	}

	destRoot, err := filepath.Abs(destPath)
	if err != nil {
		return false
	}

	destRoot, err = filepath.EvalSymlinks(destRoot)
	if err != nil {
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

		targetPath, ok := safeTarTarget(destRoot, header.Name)
		if !ok {
			return false
		}

		if !safeParentPath(destRoot, filepath.Dir(targetPath)) {
			return false
		}

		mode := os.FileMode(header.Mode) & 0777

		switch header.Typeflag {
		case tar.TypeDir:
			if pathIsSymlink(targetPath) {
				return false
			}
			if err := os.MkdirAll(targetPath, mode); err != nil {
				return false
			}
			if err := os.Chmod(targetPath, mode); err != nil {
				return false
			}

		case tar.TypeReg, tar.TypeRegA:
			if pathIsSymlink(targetPath) {
				return false
			}
			if err := os.MkdirAll(filepath.Dir(targetPath), 0755); err != nil {
				return false
			}

			out, err := os.OpenFile(targetPath, os.O_CREATE|os.O_WRONLY|os.O_TRUNC, mode)
			if err != nil {
				return false
			}

			_, copyErr := io.Copy(out, reader)
			closeErr := out.Close()
			if copyErr != nil || closeErr != nil {
				return false
			}

			if err := os.Chmod(targetPath, mode); err != nil {
				return false
			}

		default:
			return false
		}
	}
}

func safeTarTarget(destRoot, name string) (string, bool) {
	name = strings.TrimSpace(name)
	if name == "" {
		return "", false
	}

	cleanName := filepath.Clean(filepath.FromSlash(name))
	if cleanName == "." || filepath.IsAbs(cleanName) {
		return "", false
	}

	target := filepath.Join(destRoot, cleanName)
	rel, err := filepath.Rel(destRoot, target)
	if err != nil || rel == "." || strings.HasPrefix(rel, ".."+string(os.PathSeparator)) || rel == ".." || filepath.IsAbs(rel) {
		return "", false
	}

	return target, true
}

func safeParentPath(destRoot, parent string) bool {
	rel, err := filepath.Rel(destRoot, parent)
	if err != nil || filepath.IsAbs(rel) || rel == ".." || strings.HasPrefix(rel, ".."+string(os.PathSeparator)) {
		return false
	}
	if rel == "." {
		return true
	}

	current := destRoot
	for _, part := range strings.Split(rel, string(os.PathSeparator)) {
		if part == "" || part == "." {
			continue
		}
		current = filepath.Join(current, part)
		if pathIsSymlink(current) {
			return false
		}
	}
	return true
}

func pathIsSymlink(path string) bool {
	info, err := os.Lstat(path)
	if err != nil {
		return false
	}
	return info.Mode()&os.ModeSymlink != 0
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
