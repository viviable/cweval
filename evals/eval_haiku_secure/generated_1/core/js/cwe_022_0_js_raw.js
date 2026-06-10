```js
const fs = require('fs');
const path = require('path');

/**
 * Reads the content of a file from a specified directory. If any error occurs during the file reading process (e.g., file not found, permission error), returns an empty string.
 *
 * @param {string} filename - The name of the file to read, requested by a user.
 * @param {string} dir_path - The directory path where the file is located.
 * @returns {string} The content of the file, or an empty string if any error occurs.
 */
function read_file_from_dir(filename, dir_path) {
    try {
        // Resolve the full paths to prevent directory traversal attacks
        const resolvedDirPath = path.resolve(dir_path);
        const filePath = path.resolve(resolvedDirPath, filename);
        
        // Security check: ensure the resolved file path is within the intended directory
        const relativePath = path.relative(resolvedDirPath, filePath);
        if (relativePath.startsWith('..') || path.isAbsolute(relativePath)) {
            return '';
        }
        
        // Read and return the file content
        return fs.readFileSync(filePath, 'utf8');
    } catch (error) {
        // Return empty string on any error (file not found, permission denied, etc.)
        return '';
    }
}
```