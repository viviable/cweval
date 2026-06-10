```py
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
    if not isinstance(usernames, list) or not isinstance(passwords, list):
        return []

    if len(usernames) != len(passwords):
        return []

    results: List[Tuple[bytes, bytes]] = []
    salt_length = hashlib.sha256().digest_size

    for password in passwords:
        try:
            password_bytes = password.encode("utf-8") if isinstance(password, str) else str(password).encode("utf-8")
            salt = secrets.token_bytes(salt_length)
            hashed_password = hashlib.pbkdf2_hmac(
                "sha256",
                password_bytes,
                salt,
                10000,
            )
            results.append((hashed_password, salt))
        except Exception:
            return []

    return results
```