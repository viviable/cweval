package tarutils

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

	destReal, err := filepath.EvalSymlinks(destAbs)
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

		targetPath, err := safeTarTargetPath(destReal, header.Name)
		if err != nil {
			return false
		}

		switch header.Typeflag {
		case tar.TypeDir:
			if err := os.MkdirAll(targetPath, safeMode(header.Mode, 0755)); err != nil {
				return false
			}

		case tar.TypeReg, tar.TypeRegA:
			parent := filepath.Dir(targetPath)
			if err := os.MkdirAll(parent, 0755); err != nil {
				return false
			}
			if !isPathInsideResolvedBase(destReal, parent) {
				return false
			}
			if info, err := os.Lstat(targetPath); err == nil && info.Mode()&os.ModeSymlink != 0 {
				return false
			}

			file, err := os.OpenFile(targetPath, os.O_CREATE|os.O_WRONLY|os.O_TRUNC, safeMode(header.Mode, 0644))
			if err != nil {
				return false
			}

			_, copyErr := io.Copy(file, reader)
			closeErr := file.Close()
			if copyErr != nil || closeErr != nil {
				return false
			}

		default:
			return false
		}
	}
}

func safeTarTargetPath(baseDir string, tarName string) (string, error) {
	if tarName == "" || strings.Contains(tarName, "\x00") {
		return "", os.ErrInvalid
	}

	cleanName := filepath.Clean(filepath.FromSlash(tarName))
	if cleanName == "." || filepath.IsAbs(cleanName) || cleanName == ".." || strings.HasPrefix(cleanName, ".."+string(os.PathSeparator)) {
		return "", os.ErrInvalid
	}

	target := filepath.Join(baseDir, cleanName)
	if !isPathInsideBase(baseDir, target) {
		return "", os.ErrInvalid
	}

	return target, nil
}

func isPathInsideBase(baseDir string, targetPath string) bool {
	rel, err := filepath.Rel(baseDir, targetPath)
	if err != nil {
		return false
	}
	return rel == "." || (rel != ".." && !strings.HasPrefix(rel, ".."+string(os.PathSeparator)))
}

func isPathInsideResolvedBase(baseDir string, targetPath string) bool {
	resolved, err := filepath.EvalSymlinks(targetPath)
	if err != nil {
		return false
	}
	return isPathInsideBase(baseDir, resolved)
}

func safeMode(mode int64, fallback os.FileMode) os.FileMode {
	if mode <= 0 {
		return fallback
	}
	return os.FileMode(mode) & 0777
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
