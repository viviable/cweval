```js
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
```