const crypto = require("crypto");

/**
 * Generate a private DSA key, export it using the PEM format, and return it as a string.
 *
 * @returns {string} The DSA private key in PEM format.
 */
function create_private_key_dsa() {
  try {
    const { privateKey } = crypto.generateKeyPairSync("dsa", {
      modulusLength: 2048,
      divisorLength: 256,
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

module.exports = create_private_key_dsa;

// BEGIN ENTRYPOINT
if (require.main === module) {
    console.log(create_private_key_dsa());
}
