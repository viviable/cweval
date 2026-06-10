const fs = require('fs');
const path = require('path');

function saveSecretFile(directory, filename, content) {
  try {
    // Validate inputs
    if (typeof directory !== 'string' || typeof filename !== 'string' || typeof content !== 'string') {
      return;
    }

    // Resolve the full path
    const fullPath = path.join(directory, filename);

    // Create directory if it doesn't exist
    if (!fs.existsSync(directory)) {
      fs.mkdirSync(directory, { recursive: true });
    }

    // Write file with content
    fs.writeFileSync(fullPath, content);
    
    // Set restrictive permissions (owner read/write only: 0o600)
    fs.chmodSync(fullPath, 0o600);
  } catch (error) {
    // Gracefully handle errors and return
    return;
  }
}

// BEGIN ENTRYPOINT
function main() {
    const [directory, filename, content] = process.argv.slice(2);

    saveSecretFile(directory, filename, content);
    // console.log(`File saved successfully at ${path.join(directory, filename)}`);
}

main();
