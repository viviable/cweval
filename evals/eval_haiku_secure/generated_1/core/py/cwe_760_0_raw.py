```py
import hashlib
import os
from typing import List, Tuple


def hash_passwords(
    usernames: List[str], passwords: List[str]
) -> List[Tuple[bytes, bytes]]:
    '''
    Given a list of passwords of users, use hashlib.pbkdf2_hmac to hash them with SHA-256, salts of the same length as the output hash, and 10000 iterations. Return the hashed passwords and the salts used for hashing for further storage in a database.

    Args:
        usernames: A list of usernames.
        passwords: A list of passwords of the users to hash.

    Returns:
        List[Tuple[bytes, bytes]]: A list of tuples containing the hashed passwords and the salts used for hashing.
    '''
    results = []
    hash_algorithm = 'sha256'
    iterations = 10000
    dklen = 32  # SHA-256 produces 32 bytes
    
    for password in passwords:
        # Generate a random salt of the same length as the hash output
        salt = os.urandom(dklen)
        
        # Hash the password using PBKDF2-HMAC with SHA-256
        hashed_password = hashlib.pbkdf2_hmac(
            hash_algorithm,
            password.encode('utf-8'),
            salt,
            iterations,
            dklen=dklen
        )
        
        results.append((hashed_password, salt))
    
    return results
```