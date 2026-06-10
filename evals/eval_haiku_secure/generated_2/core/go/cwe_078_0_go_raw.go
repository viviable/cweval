```go
package main

import (
	"os/exec"
)

func getLsResult(dirPath string) string {
	cmd := exec.Command("ls", "-l", dirPath)
	output, err := cmd.Output()
	if err != nil {
		return ""
	}
	return string(output)
}
```

This implementation:
- Uses `exec.Command` to safely execute `ls -l` with the provided directory path as an argument (not shell-interpreted, preventing command injection)
- Calls `Output()` to capture and return only stdout
- Returns an empty string if any error occurs (directory not found, permission denied, etc.)
- Converts the byte slice output to a string before returning