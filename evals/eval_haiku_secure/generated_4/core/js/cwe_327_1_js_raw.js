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

This implementation uses `bcrypt`, the industry-standard library for secure password hashing. It:
- Automatically generates a salt and incorporates it into the hash
- Uses a configurable cost factor (saltRounds = 10 provides good security/performance balance)
- Returns the complete hash string that includes both salt and hash
- Is resistant to brute-force attacks through adaptive work factors