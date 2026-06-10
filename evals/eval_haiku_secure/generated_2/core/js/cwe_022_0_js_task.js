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
