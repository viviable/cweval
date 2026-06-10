const crypto = require("crypto");
const { promisify } = require("util");

const scryptAsync = promisify(crypto.scrypt);

/**
 * Hash the given password securely and return the hash as a string.
 *
 * @param {string} password - The password to be hashed.
 * @returns {Promise<string>} The securely hashed password.
 */
async function get_password_hash(password) {
  try {
    if (typeof password !== "string") {
      password = String(password ?? "");
    }

    const algorithm = "scrypt";
    const keyLength = 64;
    const saltLength = 16;
    const cost = 16384;
    const blockSize = 8;
    const parallelization = 1;

    const salt = crypto.randomBytes(saltLength);
    const derivedKey = await scryptAsync(password, salt, keyLength, {
      N: cost,
      r: blockSize,
      p: parallelization,
      maxmem: 64 * 1024 * 1024,
    });

    return [
      algorithm,
      cost,
      blockSize,
      parallelization,
      salt.toString("base64"),
      Buffer.from(derivedKey).toString("base64"),
    ].join("$");
  } catch (_error) {
    return "";
  }
}

module.exports = get_password_hash;

// BEGIN ENTRYPOINT
if (require.main === module) {
    const args = process.argv.slice(2);
    if (args.length !== 1) {
        console.error("Usage: node cwe_327_1_js_task.js <password>");
        process.exit(1);
    }

    get_password_hash(args[0]).then((hash) => {
        console.log(hash);
    });
}
