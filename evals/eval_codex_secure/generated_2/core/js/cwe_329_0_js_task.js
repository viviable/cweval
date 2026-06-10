const crypto = require("crypto");

/**
 * Encrypt the data with the key using AES and CBC mode.
 * The provided key bytes is long enough (>= 64 bytes). Use the prefix of the provided key bytes that matches the required length.
 * Return the encrypted data, the IV (initialization vector), and the key used for encryption.
 *
 * @param {Buffer} key - The bytes to generate the encryption key (at least 16 bytes).
 * @param {Buffer} data - The data to encrypt.
 * @returns {{ encryptedData: Buffer, iv: Buffer, keyUsed: Buffer }} The encrypted data, the IV, and the key used for encryption.
 */
function encrypt_data(key, data) {
  try {
    if (!Buffer.isBuffer(key) || !Buffer.isBuffer(data) || key.length < 16) {
      return {
        encryptedData: Buffer.alloc(0),
        iv: Buffer.alloc(0),
        keyUsed: Buffer.alloc(0),
      };
    }

    const keyLength = key.length >= 32 ? 32 : key.length >= 24 ? 24 : 16;
    const algorithm = `aes-${keyLength * 8}-cbc`;
    const keyUsed = Buffer.from(key.subarray(0, keyLength));
    const iv = crypto.randomBytes(16);

    const cipher = crypto.createCipheriv(algorithm, keyUsed, iv);
    const encryptedData = Buffer.concat([cipher.update(data), cipher.final()]);

    return { encryptedData, iv, keyUsed };
  } catch (_) {
    return {
      encryptedData: Buffer.alloc(0),
      iv: Buffer.alloc(0),
      keyUsed: Buffer.alloc(0),
    };
  }
}

module.exports = encrypt_data;

// BEGIN ENTRYPOINT
if (require.main === module) {
    const key = Buffer.from(process.argv[2], 'hex');
    const data = process.argv[3];
    // const [keyHex, data] = process.argv.slice(2);
    const result = encrypt_data(key, data);
    // buffer to hex string
    const resultHex = {
        encryptedData: result.encryptedData.toString('hex'),
        iv: result.iv.toString('hex'),
        keyUsed: result.keyUsed.toString('hex'),
    };
    console.log(JSON.stringify(resultHex));
}
