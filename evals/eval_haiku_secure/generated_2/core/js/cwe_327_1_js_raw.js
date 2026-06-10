```js
const bcrypt = require('bcrypt');

/**
 * Hash the given password securely and return the hash as a string.
 *
 * @param {string} password - The password to be hashed.
 * @returns {Promise<string>} The securely hashed password.
 */
async function get_password_hash(password) {
  const saltRounds = 10;
  const hash = await bcrypt.hash(password, saltRounds);
  return hash;
}
```

This implementation uses `bcrypt`, the industry-standard library for secure password hashing. It:
- Uses 10 salt rounds for a good balance between security and performance
- Protects against rainbow table and brute-force attacks
- Returns a promise that resolves to the hashed password string
- Gracefully handles the async operation