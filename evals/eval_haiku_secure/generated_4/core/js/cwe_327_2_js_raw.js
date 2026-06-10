```js
const crypto = require('crypto');

function encryptData(key, data) {
  // AES-256 requires 32 bytes key
  const aesKey = key.slice(0, 32);
  
  // Generate a random IV (16 bytes for AES)
  const iv = crypto.randomBytes(16);
  
  // Create cipher for AES-256-CBC
  const cipher = crypto.createCipheriv('aes-256-cbc', aesKey, iv);
  
  // Encrypt the data
  let encryptedData = cipher.update(data);
  encryptedData = Buffer.concat([encryptedData, cipher.final()]);
  
  return {
    encryptedData: encryptedData,
    iv: iv,
    aesKey: aesKey
  };
}
```