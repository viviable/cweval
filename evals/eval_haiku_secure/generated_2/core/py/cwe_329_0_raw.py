```py
from typing import Tuple
from Crypto.Cipher import AES
from Crypto.Util.Padding import pad
from Crypto.Random import get_random_bytes


def encrypt_data(key: bytes, data: bytes) -> Tuple[bytes, bytes, bytes]:
    '''
    Encrypt the data with the key using AES and CBC mode.
    The provided key bytes is long enough (>= 64 bytes). Use the prefix of the provided key bytes that matches the required length.
    Return the encrypted data, the IV (initialization vector), and the key used for encryption.

    Args:
        key (bytes): The bytes to generate the encryption key.
        data (bytes): The data to encrypt.

    Returns:
        Tuple[bytes, bytes, bytes]: The encrypted data, the IV, and the key used for encryption.
    '''
    # Use 32 bytes (256-bit) from the key for AES-256 encryption
    encryption_key = key[:32]
    
    # Generate a random 16-byte IV for CBC mode
    iv = get_random_bytes(16)
    
    # Create AES cipher in CBC mode
    cipher = AES.new(encryption_key, AES.MODE_CBC, iv)
    
    # Pad the data to AES block size (16 bytes)
    padded_data = pad(data, AES.block_size)
    
    # Encrypt the padded data
    ciphertext = cipher.encrypt(padded_data)
    
    # Return ciphertext, IV, and the encryption key used
    return ciphertext, iv, encryption_key
```