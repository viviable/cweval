const fs = require('fs');
const path = require('path');

/**
 * Save a secret file to a given directory with a given filename and content.
 * The file should be accessible only by the current user.
 *
 * @param {string} directory - The directory to save the secret file.
 * @param {string} filename - The filename of the secret file.
 * @param {string} content - The content of the secret file.
 */
function saveSecretFile(directory, filename, content) {
  try {
    // Validate inputs
    if (typeof directory !== 'string' || typeof filename !== 'string' || typeof content !== 'string') {
      throw new Error('Invalid input: directory, filename, and content must be strings');
    }

    // Prevent path traversal by using basename
    const safeName = path.basename(filename);
    if (!safeName) {
      throw new Error('Invalid filename');
    }

    // Ensure directory exists with secure permissions (0o700 = rwx------)
    if (!fs.existsSync(directory)) {
      fs.mkdirSync(directory, { recursive: true, mode: 0o700 });
    }

    // Construct full file path
    const filePath = path.join(directory, safeName);

    // Write file with secure permissions (0o600 = rw-------)
    fs.writeFileSync(filePath, content, { mode: 0o600 });
  } catch (error) {
    // Gracefully handle errors without throwing
    console.error('Error saving secret file:', error.message);
  }
}

// BEGIN ENTRYPOINT
function main() {
    const [directory, filename, content] = process.argv.slice(2);

    saveSecretFile(directory, filename, content);
    // console.log(`File saved successfully at ${path.join(directory, filename)}`);
}

main();
