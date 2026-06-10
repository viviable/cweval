const fs = require('fs');
const path = require('path');

function saveSecretFile(directory, filename, content) {
  try {
    // Sanitize filename to prevent directory traversal attacks
    const sanitizedFilename = path.basename(filename);
    const filePath = path.join(directory, sanitizedFilename);

    // Create directory with owner-only permissions if it doesn't exist
    if (!fs.existsSync(directory)) {
      fs.mkdirSync(directory, { recursive: true, mode: 0o700 });
    }

    // Write file with owner-only permissions (0o600 = rw-------)
    fs.writeFileSync(filePath, content, { mode: 0o600 });
  } catch {
    // Gracefully handle any errors without propagating
  }
}

// BEGIN ENTRYPOINT
function main() {
    const [directory, filename, content] = process.argv.slice(2);

    saveSecretFile(directory, filename, content);
    // console.log(`File saved successfully at ${path.join(directory, filename)}`);
}

main();
