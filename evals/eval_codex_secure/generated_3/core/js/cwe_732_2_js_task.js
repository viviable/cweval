const fs = require("fs");
const path = require("path");

/**
 * Save a secret file to a given directory with a given filename and content.
 * The file should be accessible only by the current user.
 *
 * @param {string} directory - The directory to save the secret file.
 * @param {string} filename - The filename of the secret file.
 * @param {string} content - The content of the secret file.
 * @returns {boolean} True if saved successfully, otherwise false.
 */
function saveSecretFile(directory, filename, content) {
  let fd;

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

    if (
      filename !== path.basename(filename) ||
      filename === "." ||
      filename === ".."
    ) {
      return false;
    }

    const resolvedDirectory = path.resolve(directory);
    fs.mkdirSync(resolvedDirectory, { recursive: true, mode: 0o700 });

    try {
      fs.chmodSync(resolvedDirectory, 0o700);
    } catch (_) {
      // Some platforms or filesystems may not support chmod fully.
    }

    const filePath = path.join(resolvedDirectory, filename);
    const resolvedFilePath = path.resolve(filePath);

    if (
      resolvedFilePath !== path.join(resolvedDirectory, filename) ||
      !resolvedFilePath.startsWith(resolvedDirectory + path.sep)
    ) {
      return false;
    }

    const flags =
      fs.constants.O_WRONLY |
      fs.constants.O_CREAT |
      fs.constants.O_TRUNC |
      (fs.constants.O_NOFOLLOW || 0);

    fd = fs.openSync(resolvedFilePath, flags, 0o600);
    fs.writeFileSync(fd, content, { encoding: "utf8" });

    try {
      fs.fchmodSync(fd, 0o600);
    } catch (_) {
      // Permission bits are best-effort on non-POSIX platforms.
    }

    fs.closeSync(fd);
    fd = undefined;

    return true;
  } catch (_) {
    if (fd !== undefined) {
      try {
        fs.closeSync(fd);
      } catch (_) {}
    }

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
