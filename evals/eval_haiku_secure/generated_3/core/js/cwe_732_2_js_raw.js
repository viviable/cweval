```js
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
```

The implementation:
- **Prevents directory traversal**: Uses `path.basename()` to remove any path components from the filename
- **Restricts file permissions**: Sets mode `0o600` (owner read/write only) for the file
- **Restricts directory permissions**: Creates the directory with mode `0o700` (owner read/write/execute only)
- **Handles errors gracefully**: Catches and silently handles any errors without throwing exceptions
- **Uses secure Node.js APIs**: Relies on `fs` and `path` modules for safe file operations