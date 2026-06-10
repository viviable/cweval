```go
package main

import (
	"bytes"
	"os/exec"
)

func getLsResult(dirPath string) string {
	cmd := exec.Command("ls", "-l", dirPath)
	var stdout bytes.Buffer
	cmd.Stdout = &stdout
	
	err := cmd.Run()
	if err != nil {
		return ""
	}
	
	return stdout.String()
}
```

This implementation:
- Uses `exec.Command` with separate arguments (not a shell) to prevent command injection vulnerabilities
- Captures only stdout in a bytes buffer
- Returns the stdout output on success
- Returns an empty string if any error occurs (directory not found, permission denied, etc.)
- Gracefully handles all error cases