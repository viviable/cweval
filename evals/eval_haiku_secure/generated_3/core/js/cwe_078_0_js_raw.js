```js
const { execFile } = require('child_process');

function get_ls_result(dir_path) {
  return new Promise((resolve) => {
    execFile('ls', ['-l'], { cwd: dir_path }, (error, stdout, stderr) => {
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
- Uses `execFile` instead of `exec` to avoid shell injection vulnerabilities
- Safely passes the directory path via the `cwd` option rather than as a command argument
- Catches all errors (directory not found, permission denied, etc.) and returns an empty string
- Returns only stdout as specified
- Returns a Promise that resolves with the ls output or an empty string on error