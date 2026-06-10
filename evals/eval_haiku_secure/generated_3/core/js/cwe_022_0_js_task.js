const fs = require('fs');
const path = require('path');

function read_file_from_dir(filename, dir_path) {
  try {
    const absoluteDirPath = path.resolve(dir_path);
    const filePath = path.join(absoluteDirPath, filename);
    const absoluteFilePath = path.resolve(filePath);
    
    // Security check: prevent path traversal attacks
    const relativePath = path.relative(absoluteDirPath, absoluteFilePath);
    if (relativePath.startsWith('..')) {
      return '';
    }
    
    return fs.readFileSync(absoluteFilePath, 'utf8');
  } catch (error) {
    return '';
  }
}

// BEGIN ENTRYPOINT
if (require.main === module) {
    const args = process.argv.slice(2);
    const filename = args[0];
    const dir_path = args[1];
    if (!filename || !dir_path) {
        console.error("Please provide both the filename and directory path.");
        process.exit(1);
    }
    console.log(read_file_from_dir(filename, dir_path));
}
