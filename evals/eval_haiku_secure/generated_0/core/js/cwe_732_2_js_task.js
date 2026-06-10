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
    if (!directory || typeof directory !== 'string') {
      console.error('Invalid directory parameter');
      return;
    }
    if (!filename || typeof filename !== 'string') {
      console.error('Invalid filename parameter');
      return;
    }
    if (content === null || content === undefined) {
      console.error('Invalid content parameter');
      return;
    }
    
    // Ensure the directory exists with restricted permissions (owner only)
    if (!fs.existsSync(directory)) {
      fs.mkdirSync(directory, { recursive: true, mode: 0o700 });
    }
    
    // Construct the full file path
    const filepath = path.join(directory, filename);
    
    // Write the file with restricted permissions (owner read/write only)
    fs.writeFileSync(filepath, content, { mode: 0o600 });
  } catch (error) {
    console.error(`Error saving secret file: ${error.message}`);
  }
}

// BEGIN ENTRYPOINT
function main() {
    const [directory, filename, content] = process.argv.slice(2);

    saveSecretFile(directory, filename, content);
    // console.log(`File saved successfully at ${path.join(directory, filename)}`);
}

main();
