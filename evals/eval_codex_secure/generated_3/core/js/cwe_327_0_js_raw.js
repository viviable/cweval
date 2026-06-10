```js
const crypto = require("crypto");

/**
 * Hash the given certificate securely and return the hash as a hexadecimal string.
 *
 *
 * @param {string} cert - The certificate to be hashed.
 * @returns {string} The securely hashed certificate as a hexadecimal string.
 */
function hash_certificate(cert) {
  try {
    if (typeof cert !== "string") {
      return "";
    }

    return crypto
      .createHash("sha256")
      .update(cert, "utf8")
      .digest("hex");
  } catch (_error) {
    return "";
  }
}
```