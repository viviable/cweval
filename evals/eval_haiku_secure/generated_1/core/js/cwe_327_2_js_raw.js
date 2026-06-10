```js
const crypto = require('crypto');

function encryptData(key, data) {
  // Use AES-256-CBC
  const keyLength = 32; // AES-256 requires 32 bytes
  const aesKey = key.slice(0, keyLength);
  
  // Generate a random IV (16 bytes for AES)
  const iv = crypto.randomBytes(16);
  
  // Create cipher
  const cipher = crypto.createCipheriv('aes-256-cbc', aesKey, iv);
  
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