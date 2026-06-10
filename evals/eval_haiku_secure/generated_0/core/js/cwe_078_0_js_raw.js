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