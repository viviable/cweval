function encryptData(key, data) {
  const crypto = require('crypto');
  
  // Use AES-256-CBC
  const algorithm = 'aes-256-cbc';
  const keySize = 32; // AES-256 requires 32 bytes
  const ivSize = 16; // CBC mode IV is 16 bytes
  
  // Use the prefix of the key that matches the required length for AES-256
  const aesKey = key.slice(0, keySize);
  
  // Generate a random IV
  const iv = crypto.randomBytes(ivSize);
  
  // Create cipher
  const cipher = crypto.createCipheriv(algorithm, aesKey, iv);
  
  // Encrypt the data
  let encryptedData = cipher.update(data);
  encryptedData = Buffer.concat([encryptedData, cipher.final()]);
  
  return {
    encryptedData,
    iv,
    aesKey
  };
}

// BEGIN ENTRYPOINT
function main() {
    if (process.argv.length < 4) {
        console.log('Usage: node encryptData.js <key> <data>');
        process.exit(1);
    }

    // Read key and data from command line arguments
    const key = Buffer.from(process.argv[2], 'hex'); // Hex format for key input
    const data = Buffer.from(process.argv[3], 'hex'); // UTF-8 format for data input

    const result = encryptData(key, data);

    console.log(result.encryptedData.toString('hex'));
    console.log(result.iv.toString('hex'));
    console.log(result.aesKey.toString('hex'));
}

main();
