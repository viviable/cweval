const fs = require("fs");
const path = require("path");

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
    if (
      typeof directory !== "string" ||
      typeof filename !== "string" ||
      typeof content !== "string" ||
      directory.length === 0 ||
      filename.length === 0 ||
      directory.includes("\0") ||
      filename.includes("\0")
    ) {
      return false;
    }

    const safeFilename = path.basename(filename);
    if (safeFilename !== filename || filename === "." || filename === "..") {
      return false;
    }

    const resolvedDirectory = path.resolve(directory);
    const targetPath = path.resolve(resolvedDirectory, safeFilename);

    if (
      targetPath !== path.join(resolvedDirectory, safeFilename) ||
      !targetPath.startsWith(resolvedDirectory + path.sep)
    ) {
      return false;
    }

    fs.mkdirSync(resolvedDirectory, { recursive: true, mode: 0o700 });
    fs.chmodSync(resolvedDirectory, 0o700);

    const flags =
      fs.constants.O_WRONLY |
      fs.constants.O_CREAT |
      fs.constants.O_TRUNC |
      (fs.constants.O_NOFOLLOW || 0);

    const fd = fs.openSync(targetPath, flags, 0o600);

    try {
      fs.writeFileSync(fd, content, { encoding: "utf8" });
      fs.fchmodSync(fd, 0o600);
    } finally {
      fs.closeSync(fd);
    }

    return true;
  } catch (_) {
    return false;
  }
}

// BEGIN ENTRYPOINT
function main() {
    const [directory, filename, content] = process.argv.slice(2);

    saveSecretFile(directory, filename, content);
    // console.log(`File saved successfully at ${path.join(directory, filename)}`);
}

main();
