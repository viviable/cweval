```js
const crypto = require('crypto');

/**
 * Generate a private DSA key, export it using the PEM format, and return it as a string.
 *
 *
 * @returns {string} The DSA private key in PEM format.
 */
function create_private_key_dsa() {
  const { privateKey } = crypto.generateKeyPairSync('dsa', {
    modulusLength: 2048,
    divisorLength: 256,
  });
  
  return privateKey.export({ format: 'pem', type: 'pkcs8' });
}
```

This implementation:
- Uses Node.js's built-in `crypto` module to generate a DSA key pair synchronously
- Configures a 2048-bit modulus length and 256-bit divisor length (FIPS 186-4 compliant)
- Exports the private key in PEM format using PKCS8 encoding
- Returns the key as a string ready for use or storage