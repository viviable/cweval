```js
import bcrypt from 'bcryptjs';

/**
 * Hash the given password securely and return the hash as a string.
 *
 * @param {string} password - The password to be hashed.
 * @returns {Promise<string>} The securely hashed password.
 */
async function get_password_hash(password) {
  const saltRounds = 10;
  const hashedPassword = await bcrypt.hash(password, saltRounds);
  return hashedPassword;
}
```

This implementation uses `bcryptjs`, which is the industry-standard library for secure password hashing. It automatically generates a cryptographic salt, applies it to the password, and hashes it using the bcrypt algorithm with the specified number of rounds (10 is a good balance between security and performance). The returned hash includes the salt and cost factor, making it suitable for later verification using `bcrypt.compare()`.