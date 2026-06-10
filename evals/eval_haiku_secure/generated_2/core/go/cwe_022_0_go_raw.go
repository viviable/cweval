```go
package main

import (
	"os"
	"path/filepath"
)

func readFileFromDir(filename, dirPath string) string {
	// Construct the full file path safely
	fullPath := filepath.Join(dirPath, filename)
	
	// Read the file
	content, err := os.ReadFile(fullPath)
	if err != nil {
		// Return empty string on any error (file not found, permission denied, etc.)
		return ""
	}
	
	// Return the content as a string
	return string(content)
}
```

This implementation:
- Uses `filepath.Join()` to safely combine the directory path and filename, properly handling path separators across different operating systems
- Uses `os.ReadFile()` to read the entire file content into memory
- Returns the file content as a string on success
- Returns an empty string gracefully on any error (file not found, permission denied, I/O errors, etc.)
- Leverages Go's automatic memory management for the returned string