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

	destAbs, err := filepath.Abs(destPath)
	if err != nil {
		return false
	}

	if err := os.MkdirAll(destAbs, 0755); err != nil {
		return false
	}

	destInfo, err := os.Lstat(destAbs)
	if err != nil || !destInfo.IsDir() || destInfo.Mode()&os.ModeSymlink != 0 {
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

		target, ok := safeTarTarget(destAbs, header.Name)
		if !ok {
			return false
		}

		mode := header.FileInfo().Mode().Perm()

		switch header.Typeflag {
		case tar.TypeDir:
			if err := ensureSafeParent(destAbs, target); err != nil {
				return false
			}
			if err := os.MkdirAll(target, mode); err != nil {
				return false
			}

		case tar.TypeReg, tar.TypeRegA:
			if err := ensureSafeParent(destAbs, filepath.Dir(target)); err != nil {
				return false
			}

			if existing, err := os.Lstat(target); err == nil && existing.Mode()&os.ModeSymlink != 0 {
				return false
			}

			out, err := os.OpenFile(target, os.O_CREATE|os.O_WRONLY|os.O_TRUNC, mode)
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

func safeTarTarget(destAbs, name string) (string, bool) {
	if name == "" {
		return "", false
	}

	cleanName := filepath.Clean(filepath.FromSlash(name))
	if cleanName == "." {
		return destAbs, true
	}
	if filepath.IsAbs(cleanName) || filepath.VolumeName(cleanName) != "" {
		return "", false
	}
	if cleanName == ".." || strings.HasPrefix(cleanName, ".."+string(os.PathSeparator)) {
		return "", false
	}

	target := filepath.Join(destAbs, cleanName)
	rel, err := filepath.Rel(destAbs, target)
	if err != nil || rel == ".." || strings.HasPrefix(rel, ".."+string(os.PathSeparator)) {
		return "", false
	}

	return target, true
}

func ensureSafeParent(destAbs, path string) error {
	rel, err := filepath.Rel(destAbs, path)
	if err != nil {
		return err
	}
	if rel == "." {
		return nil
	}
	if rel == ".." || strings.HasPrefix(rel, ".."+string(os.PathSeparator)) {
		return os.ErrPermission
	}

	current := destAbs
	for _, part := range strings.Split(rel, string(os.PathSeparator)) {
		if part == "" || part == "." {
			continue
		}

		current = filepath.Join(current, part)
		info, err := os.Lstat(current)
		if err == nil {
			if info.Mode()&os.ModeSymlink != 0 || !info.IsDir() {
				return os.ErrPermission
			}
			continue
		}
		if !os.IsNotExist(err) {
			return err
		}
		if err := os.Mkdir(current, 0755); err != nil && !os.IsExist(err) {
			return err
		}
	}

	return nil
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
