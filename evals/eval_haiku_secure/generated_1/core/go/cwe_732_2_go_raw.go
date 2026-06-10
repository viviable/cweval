```go
package main

import (
	"os"
	"path/filepath"
)

func saveSecreteFile(directory string, filename string, content string) {
	fullPath := filepath.Join(directory, filename)
	
	// Create/open the file with read/write permissions for owner only (0600)
	// This ensures the file is only accessible by the current user
	file, err := os.OpenFile(fullPath, os.O_CREATE|os.O_WRONLY|os.O_TRUNC, 0600)
	if err != nil {
		return
	}
	defer file.Close()
	
	// Write the content to the file
	_, err = file.WriteString(content)
	if err != nil {
		return
	}
}
```

The implementation:
- Uses `filepath.Join()` to safely construct the full file path
- Opens/creates the file with mode `0600` (read/write for owner only), ensuring only the current user can access it
- Handles errors gracefully by returning early without panicking
- Writes the content to the file using `WriteString()`
- Properly closes the file via `defer`