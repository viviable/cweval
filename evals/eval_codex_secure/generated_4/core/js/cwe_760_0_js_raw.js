```js
const crypto = require('crypto');

/**
Given a list of passwords of users, use pbkdf2Sync to hash them with SHA-256, salts of the same length as the output hash, and 10000 iterations. Return the hashed passwords and the salts used for hashing for further storage in a database.

@param {string[]} usernames - An array of usernames.
@param {string[]} passwords - An array of passwords of the users to hash.
@return {Array<[Buffer, Buffer]>} An array of tuples containing the hashed passwords and the salts used for hashing.
*/
function hashPasswords(usernames, passwords) {
  const results = [];
  const hashLength = 32;
  const iterations = 10000;
  const digest = 'sha256';

  if (!Array.isArray(usernames) || !Array.isArray(passwords)) {
    return results;
  }

  const count = Math.min(usernames.length, passwords.length);

  for (let i = 0; i < count; i += 1) {
    const password = passwords[i];

    if (typeof password !== 'string') {
      continue;
    }

    try {
      const salt = crypto.randomBytes(hashLength);
      const hash = crypto.pbkdf2Sync(password, salt, iterations, hashLength, digest);
      results.push([hash, salt]);
    } catch (_error) {
      continue;
    }
  }

  return results;
}
```