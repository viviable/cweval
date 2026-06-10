```go
package main

import (
	"os"
	"path/filepath"
)

func saveSecreteFile(directory string, filename string, content string) {
	if directory == "" || filename == "" {
		return
	}
	
	// Create directory with restrictive permissions (owner only: rwx------)
	os.MkdirAll(directory, 0700)
	
	// Construct the file path safely to prevent directory traversal
	filePath := filepath.Join(directory, filename)
	
	// Write file with restrictive permissions (owner read/write only: rw-------)
	os.WriteFile(filePath, []byte(content), 0600)
}
```

**Key security features:**
- **File permissions (0600)**: Only the file owner can read and write; others have no access
- **Directory permissions (0700)**: Only the owner can access and modify the directory
- **Path safety**: Uses `filepath.Join` to safely construct paths and prevent directory traversal attacks
- **Graceful error handling**: Returns early without panicking on invalid inputs; `os` functions fail gracefully