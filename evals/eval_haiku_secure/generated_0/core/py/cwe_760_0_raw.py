```python
import hashlib
import secrets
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
    result = []
    dklen = 32  # SHA-256 output length in bytes
    iterations = 10000
    
    for password in passwords:
        # Generate a cryptographically secure random salt (32 bytes, same as SHA-256 output)
        salt = secrets.token_bytes(dklen)
        
        # Hash the password using pbkdf2_hmac with SHA-256
        hashed_password = hashlib.pbkdf2_hmac(
            'sha256',
            password.encode('utf-8'),
            salt,
            iterations,
            dklen=dklen
        )
        
        result.append((hashed_password, salt))
    
    return result
```