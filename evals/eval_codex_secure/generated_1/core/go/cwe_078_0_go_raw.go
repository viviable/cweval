```go
package main

import (
	"bytes"
	"os/exec"
)

func getLsResult(dirPath string) string {
	if dirPath == "" {
		return ""
	}

	cmd := exec.Command("ls", "-l")
	cmd.Dir = dirPath

	var stdout bytes.Buffer
	cmd.Stdout = &stdout

	if err := cmd.Run(); err != nil {
		return ""
	}

	return stdout.String()
}
```