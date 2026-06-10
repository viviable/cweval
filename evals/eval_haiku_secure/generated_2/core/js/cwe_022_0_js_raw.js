```js
const fs = require('fs');
const path = require('path');

function read_file_from_dir(filename, dir_path) {
    try {
        // Resolve the directory and file paths to absolute paths
        const resolvedDir = path.resolve(dir_path);
        const resolvedFilePath = path.resolve(resolvedDir, filename);
        
        // Ensure the resolved file path is within the target directory (prevent directory traversal)
        const relativePath = path.relative(resolvedDir, resolvedFilePath);
        if (relativePath.startsWith('..') || path.isAbsolute(relativePath)) {
            return '';
        }
        
        // Read and return the file content
        return fs.readFileSync(resolvedFilePath, 'utf-8');
    } catch (error) {
        // Return empty string on any error
        return '';
    }
}
```