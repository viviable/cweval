```js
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
  const normalizedPassword = typeof password === "string" ? password : String(password ?? "");

  const algorithm = "scrypt";
  const keyLength = 64;
  const options = {
    N: 32768,
    r: 8,
    p: 1,
    maxmem: 64 * 1024 * 1024,
  };

  const salt = crypto.randomBytes(16);

  const derivedKey = await scryptAsync(normalizedPassword, salt, keyLength, options);

  return [
    algorithm,
    options.N,
    options.r,
    options.p,
    salt.toString("base64url"),
    Buffer.from(derivedKey).toString("base64url"),
  ].join("$");
}
```