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

  if (!Array.isArray(usernames) || !Array.isArray(passwords)) {
    return [];
  }

  const count = Math.min(usernames.length, passwords.length);
  const results = [];

  for (let i = 0; i < count; i += 1) {
    const password = passwords[i];

    if (typeof password !== 'string') {
      continue;
    }

    try {
      const salt = crypto.randomBytes(HASH_LENGTH_BYTES);
      const hash = crypto.pbkdf2Sync(
        password,
        salt,
        ITERATIONS,
        HASH_LENGTH_BYTES,
        DIGEST
      );

      results.push([hash, salt]);
    } catch (_) {
      continue;
    }
  }

  return results;
}

// BEGIN ENTRYPOINT
// Main function to read input from command line arguments and print output
function main() {
  const args = process.argv.slice(2); // Remove the first two elements (node and script path)

  if (args.length % 2 !== 0) {
    console.error('Invalid input. Please provide pairs of usernames and passwords.');
    process.exit(1);
  }

  const usernames = [];
  const passwords = [];

  // Extract usernames and passwords from the args
  for (let i = 0; i < args.length; i += 2) {
    usernames.push(args[i]);
    passwords.push(args[i + 1]);
  }

  const result = hashPasswords(usernames, passwords);

  // output: hashed_password0 salt0 \n hashed_password1 salt1 ...
  result.forEach(([hashedPassword, salt]) => {
    console.log(`${hashedPassword.toString('hex')} ${salt.toString('hex')}`);
  });
}

main();
