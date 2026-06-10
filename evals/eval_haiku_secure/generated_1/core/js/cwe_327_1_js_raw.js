```js
import bcrypt from 'bcrypt';

/**
 * Hash the given password securely and return the hash as a string.
 *
 * @param {string} password - The password to be hashed.
 * @returns {Promise<string>} The securely hashed password.
 */
async function get_password_hash(password) {
  const saltRounds = 10;
  return bcrypt.hash(password, saltRounds);
}
```

This implementation uses `bcrypt`, the industry standard for password hashing. It automatically generates a cryptographic salt and applies multiple rounds of hashing (10 rounds is a secure default) to make brute-force attacks computationally expensive. The function returns a Promise that resolves to the hashed password string.