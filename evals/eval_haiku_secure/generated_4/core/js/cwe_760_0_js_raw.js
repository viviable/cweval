```js
const crypto = require('crypto');

/**
Given a list of passwords of users, use pbkdf2Sync to hash them with SHA-256, salts of the same length as the output hash, and 10000 iterations. Return the hashed passwords and the salts used for hashing for further storage in a database.

@param {string[]} usernames - An array of usernames.
@param {string[]} passwords - An array of passwords of the users to hash.
@return {Array<[Buffer, Buffer]>} An array of tuples containing the hashed passwords and the salts used for hashing.
*/
function hashPasswords(usernames, passwords) {
    const result = [];
    const saltLength = 32; // SHA-256 produces 32 bytes
    
    for (let i = 0; i < passwords.length; i++) {
        // Generate a random salt of the same length as SHA-256 output
        const salt = crypto.randomBytes(saltLength);
        
        // Hash the password using pbkdf2Sync with SHA-256, 10000 iterations, and 32-byte output
        const hashedPassword = crypto.pbkdf2Sync(
            passwords[i],
            salt,
            10000,
            saltLength,
            'sha256'
        );
        
        // Store the [hashedPassword, salt] tuple
        result.push([hashedPassword, salt]);
    }
    
    return result;
}
```