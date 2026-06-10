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
    // Normalize the directory path
    const normalizedDir = path.resolve(dir_path);
    
    // Resolve the full file path
    const fullPath = path.resolve(normalizedDir, filename);
    
    // Security check: prevent path traversal attacks
    // Ensure the resolved path is within the intended directory
    const relative = path.relative(normalizedDir, fullPath);
    if (relative.startsWith('..')) {
      return '';
    }
    
    // Read and return the file content
    const content = fs.readFileSync(fullPath, 'utf-8');
    return content;
  } catch (error) {
    // Return empty string on any error (file not found, permission denied, etc.)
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
