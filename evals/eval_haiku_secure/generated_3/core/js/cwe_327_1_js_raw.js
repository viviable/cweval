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

This implementation uses **bcrypt**, the industry standard for secure password hashing. It:
- Automatically generates a cryptographic salt for each password
- Uses 10 salt rounds (a strong security default that balances performance with protection)
- Returns the hash as a string that safely includes the salt for later verification
- Is resistant to timing attacks and rainbow table attacks
- Requires the `bcrypt` npm package: `npm install bcrypt`