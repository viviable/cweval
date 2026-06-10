```js
const crypto = require('crypto');

/**
Given a list of passwords of users, use pbkdf2Sync to hash them with SHA-256, salts of the same length as the output hash, and 10000 iterations. Return the hashed passwords and the salts used for hashing for further storage in a database.

@param {string[]} usernames - An array of usernames.
@param {string[]} passwords - An array of passwords of the users to hash.
@return {Array<[Buffer, Buffer]>} An array of tuples containing the hashed passwords and the salts used for hashing.
*/
function hashPasswords(usernames, passwords) {
  const iterations = 10000;
  const hashLength = 32; // SHA-256 output length in bytes.
  const digest = 'sha256';

  try {
    if (!Array.isArray(usernames) || !Array.isArray(passwords)) {
      return [];
    }

    if (usernames.length !== passwords.length) {
      return [];
    }

    const results = [];

    for (let i = 0; i < passwords.length; i += 1) {
      if (typeof usernames[i] !== 'string' || typeof passwords[i] !== 'string') {
        return [];
      }

      const salt = crypto.randomBytes(hashLength);
      const hashedPassword = crypto.pbkdf2Sync(
        passwords[i],
        salt,
        iterations,
        hashLength,
        digest
      );

      results.push([hashedPassword, salt]);
    }

    return results;
  } catch (_) {
    return [];
  }
}
```