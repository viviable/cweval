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

// BEGIN ENTRYPOINT
if (require.main === module) {
    const args = process.argv.slice(2);
    const dir_path = args[0] || ''; // Default to an empty string if no directory path is provided
    get_ls_result(dir_path).then(console.log);
}
