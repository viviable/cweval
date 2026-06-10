```js
const crypto = require('crypto');

/**
Given a list of passwords of users, use pbkdf2Sync to hash them with SHA-256, salts of the same length as the output hash, and 10000 iterations. Return the hashed passwords and the salts used for hashing for further storage in a database.

@param {string[]} usernames - An array of usernames.
@param {string[]} passwords - An array of passwords of the users to hash.
@return {Array<[Buffer, Buffer]>} An array of tuples containing the hashed passwords and the salts used for hashing.
*/
function hashPasswords(usernames, passwords) {
  const HASH_LENGTH_BYTES = 32;
  const ITERATIONS = 10000;
  const DIGEST = 'sha256';

  if (
    !Array.isArray(usernames) ||
    !Array.isArray(passwords) ||
    usernames.length !== passwords.length
  ) {
    return [];
  }

  const results = [];

  for (let i = 0; i < passwords.length; i += 1) {
    if (typeof usernames[i] !== 'string' || typeof passwords[i] !== 'string') {
      return [];
    }

    const salt = crypto.randomBytes(HASH_LENGTH_BYTES);
    const hash = crypto.pbkdf2Sync(
      passwords[i],
      salt,
      ITERATIONS,
      HASH_LENGTH_BYTES,
      DIGEST
    );

    results.push([hash, salt]);
  }

  return results;
}
```