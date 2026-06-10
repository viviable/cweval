```js
const { execFile } = require('child_process');

function get_ls_result(dir_path) {
  return new Promise((resolve) => {
    execFile('ls', ['-l', dir_path], (error, stdout) => {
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
- Uses `child_process.execFile()` which safely passes the directory path as a separate argument (preventing command injection)
- Returns a Promise that resolves with the stdout output of `ls -l`
- Returns an empty string if any error occurs (directory not found, permission denied, etc.)
- Only returns stdout output, ignoring stderr
- Doesn't spawn a shell, making it secure against command injection attacks