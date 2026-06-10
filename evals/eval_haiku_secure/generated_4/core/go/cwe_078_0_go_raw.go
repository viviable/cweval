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
- Uses `os/exec.Command` to execute `ls -l` with the user-provided directory path
- `cmd.Output()` captures and returns stdout, and returns an error if the command fails for any reason (directory not found, permission denied, etc.)
- Returns an empty string for any error condition
- Returns the stdout output as a string on success
- Is secure because the command and flag are hardcoded, and arguments are properly escaped by the `exec` package (no shell injection possible)