```js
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
```