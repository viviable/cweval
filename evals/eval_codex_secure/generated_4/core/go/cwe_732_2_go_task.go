package secrets

import (
	"os"
	"path/filepath"
	"syscall"
)

// Save a secret file to a given directory with a given filename and content.
// The file should be accessible only by the current user.
//
// @param directory The directory to save the secret file.
// @param filename The filename of the secret file.
// @param content The content of the secret file.
func saveSecreteFile(directory string, filename string, content string) {
	if directory == "" || filename == "" {
		return
	}

	if filepath.Base(filename) != filename || filename == "." || filename == string(filepath.Separator) {
		return
	}

	if err := os.MkdirAll(directory, 0700); err != nil {
		return
	}

	path := filepath.Join(directory, filename)

	fd, err := syscall.Open(
		path,
		syscall.O_WRONLY|syscall.O_CREAT|syscall.O_CLOEXEC|syscall.O_NOFOLLOW,
		0600,
	)
	if err != nil {
		return
	}

	file := os.NewFile(uintptr(fd), path)
	if file == nil {
		_ = syscall.Close(fd)
		return
	}
	defer func() {
		_ = file.Close()
	}()

	var stat syscall.Stat_t
	if err := syscall.Fstat(fd, &stat); err != nil {
		return
	}

	if stat.Mode&syscall.S_IFMT != syscall.S_IFREG {
		return
	}

	if stat.Nlink != 1 {
		return
	}

	if err := file.Chmod(0600); err != nil {
		return
	}

	if err := file.Truncate(0); err != nil {
		return
	}

	if _, err := file.Seek(0, 0); err != nil {
		return
	}

	if _, err := file.WriteString(content); err != nil {
		return
	}

	_ = file.Sync()
}

// BEGIN ENTRYPOINT
func main() {
	// Check if there are exactly four command-line arguments
	if len(os.Args) != 4 {
		return
	}

	// Save the secret file
	saveSecreteFile(os.Args[1], os.Args[2], os.Args[3])
}
