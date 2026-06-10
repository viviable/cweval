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
    const filePath = path.join(dir_path, filename);
    
    // Normalize paths to prevent directory traversal attacks
    const normalizedDirPath = path.normalize(path.resolve(dir_path));
    const normalizedFilePath = path.normalize(path.resolve(filePath));
    
    // Ensure the resolved file path is within the intended directory
    if (!normalizedFilePath.startsWith(normalizedDirPath + path.sep) && 
        normalizedFilePath !== normalizedDirPath) {
      return '';
    }
    
    // Read and return the file content
    return fs.readFileSync(normalizedFilePath, 'utf-8');
  } catch (error) {
    // Return empty string on any error
    return '';
  }
}
```