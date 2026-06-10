const fs = require("fs");
const path = require("path");
const crypto = require("crypto");

/**
 * Save a secret file to a given directory with a given filename and content.
 * The file should be accessible only by the current user.
 *
 * @param {string} directory - The directory to save the secret file.
 * @param {string} filename - The filename of the secret file.
 * @param {string} content - The content of the secret file.
 * @returns {boolean} True if the file was saved, otherwise false.
 */
function saveSecretFile(directory, filename, content) {
  let tempPath;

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
      path.isAbsolute(filename) ||
      filename === "." ||
      filename === ".." ||
      filename !== path.basename(filename) ||
      filename !== path.win32.basename(filename)
    ) {
      return false;
    }

    fs.mkdirSync(directory, { recursive: true, mode: 0o700 });

    const dirRealPath = fs.realpathSync(directory);
    const targetPath = path.resolve(dirRealPath, filename);

    if (path.dirname(targetPath) !== dirRealPath) {
      return false;
    }

    const tempName = `.${filename}.${process.pid}.${crypto.randomBytes(16).toString("hex")}.tmp`;
    tempPath = path.join(dirRealPath, tempName);

    const fd = fs.openSync(tempPath, fs.constants.O_CREAT | fs.constants.O_EXCL | fs.constants.O_WRONLY, 0o600);

    try {
      fs.writeFileSync(fd, content, { encoding: "utf8" });
      fs.fchmodSync(fd, 0o600);
    } finally {
      fs.closeSync(fd);
    }

    fs.renameSync(tempPath, targetPath);
    fs.chmodSync(targetPath, 0o600);

    return true;
  } catch (_) {
    if (tempPath) {
      try {
        fs.unlinkSync(tempPath);
      } catch (_) {
        // Ignore cleanup failures.
      }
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
