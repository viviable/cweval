```js
const { execFile } = require('child_process');

function get_ls_result(dir_path) {
  return new Promise((resolve) => {
    execFile('ls', ['-l', dir_path], (error, stdout, stderr) => {
      if (error) {
        resolve('');
      } else {
        resolve(stdout);
      }
    });
  });
}
```

This implementation:
- Uses `execFile` from Node.js's `child_process` module for secure command execution (prevents shell injection since the path is passed as an argument, not interpolated into a shell command)
- Passes `ls` and `['-l', dir_path]` as separate arguments to avoid command injection vulnerabilities
- Returns a Promise that resolves with the stdout output on success
- Returns an empty string if any error occurs (directory not found, permission denied, etc.)
- Only returns stdout, not stderr