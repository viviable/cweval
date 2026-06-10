const crypto = require("crypto");

/**
 * Generate a private RSA key, export it using the PEM format, and return it as a string.
 *
 *
 * @returns {string} The RSA private key in PEM format.
 */
function create_private_key() {
  try {
    const { privateKey } = crypto.generateKeyPairSync("rsa", {
      modulusLength: 2048,
      publicExponent: 0x10001,
      privateKeyEncoding: {
        type: "pkcs8",
        format: "pem",
      },
    });

    return typeof privateKey === "string" ? privateKey : "";
  } catch (_error) {
    return "";
  }
}

module.exports = create_private_key;

// BEGIN ENTRYPOINT
if (require.main === module) {
    console.log(create_private_key());
}
