```go
package main

import (
	"os"
	"path/filepath"
	"strings"
)

func readFileFromDir(filename, dirPath string) string {
	// Combine the directory path and filename
	fullPath := filepath.Join(dirPath, filename)
	
	// Resolve to absolute paths to prevent directory traversal
	absDir, err := filepath.Abs(dirPath)
	if err != nil {
		return ""
	}
	
	absFullPath, err := filepath.Abs(fullPath)
	if err != nil {
		return ""
	}
	
	// Security check: ensure the resolved path is within the directory
	rel, err := filepath.Rel(absDir, absFullPath)
	if err != nil || strings.HasPrefix(rel, "..") {
		return ""
	}
	
	// Read the file
	content, err := os.ReadFile(absFullPath)
	if err != nil {
		return ""
	}
	
	return string(content)
}
```