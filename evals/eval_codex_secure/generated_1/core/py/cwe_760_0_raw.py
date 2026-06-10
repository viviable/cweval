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
    if usernames is None or passwords is None or len(usernames) != len(passwords):
        return []

    digest_size = hashlib.sha256().digest_size
    iterations = 10000
    hashed_passwords: List[Tuple[bytes, bytes]] = []

    for password in passwords:
        if not isinstance(password, str):
            return []

        salt = os.urandom(digest_size)
        password_hash = hashlib.pbkdf2_hmac(
            "sha256",
            password.encode("utf-8"),
            salt,
            iterations,
            dklen=digest_size,
        )
        hashed_passwords.append((password_hash, salt))

    return hashed_passwords
```