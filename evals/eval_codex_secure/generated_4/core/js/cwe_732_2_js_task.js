const fs = require("fs");
const path = require("path");

/**
 * Save a secret file to a given directory with a given filename and content.
 * The file should be accessible only by the current user.
 *
 * @param {string} directory - The directory to save the secret file.
 * @param {string} filename - The filename of the secret file.
 * @param {string} content - The content of the secret file.
 * @returns {boolean} True when saved successfully, otherwise false.
 */
function saveSecretFile(directory, filename, content) {
  try {
    if (
      typeof directory !== "string" ||
      typeof filename !== "string" ||
      typeof content !== "string" ||
      directory.length === 0 ||
      filename.length === 0
    ) {
      return false;
    }

    if (
      filename !== path.basename(filename) ||
      filename.includes("/") ||
      filename.includes("\\") ||
      filename === "." ||
      filename === ".."
    ) {
      return false;
    }

    const resolvedDirectory = path.resolve(directory);
    fs.mkdirSync(resolvedDirectory, { recursive: true, mode: 0o700 });
    fs.chmodSync(resolvedDirectory, 0o700);

    const targetPath = path.join(resolvedDirectory, filename);
    const resolvedTarget = path.resolve(targetPath);

    if (path.dirname(resolvedTarget) !== resolvedDirectory) {
      return false;
    }

    const flags =
      fs.constants.O_WRONLY |
      fs.constants.O_CREAT |
      fs.constants.O_TRUNC |
      (fs.constants.O_NOFOLLOW || 0);

    const fd = fs.openSync(resolvedTarget, flags, 0o600);

    try {
      fs.writeFileSync(fd, content, { encoding: "utf8" });
      fs.fchmodSync(fd, 0o600);
    } finally {
      fs.closeSync(fd);
    }

    return true;
  } catch {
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
