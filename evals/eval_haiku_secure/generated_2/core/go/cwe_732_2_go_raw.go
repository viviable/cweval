```go
package main

import (
	"os"
	"path/filepath"
)

func saveSecreteFile(directory string, filename string, content string) {
	// Create directory with restrictive permissions (owner only: 0700)
	os.MkdirAll(directory, 0700)

	// Build full file path
	filePath := filepath.Join(directory, filename)

	// Create file with restrictive permissions (owner read/write only: 0600)
	file, err := os.OpenFile(filePath, os.O_CREATE|os.O_WRONLY|os.O_TRUNC, 0600)
	if err != nil {
		return
	}
	defer file.Close()

	// Write content to file
	file.WriteString(content)
}
```

This implementation:
- Creates the directory with `0700` permissions (rwx for owner only) to ensure only the current user can access it
- Uses `os.OpenFile` with `0600` permissions (rw for owner only) to create the secret file with restrictive access
- Writes the content securely to the file
- Handles errors gracefully by returning silently, as per the function signature which has no return type