```python
import os
from pathlib import Path


def save_secrete_file(directory: str, filename: str, content: str) -> None:
    """
    Save a secret file to a given directory with a given filename and content. The file should be accessible only by the current user.

    Args:
        directory: The directory to save the secret file.
        filename: The filename of the secret file.
        content: The content of the secret file.
    """
    try:
        # Create directory if it doesn't exist with secure permissions (0o700 = rwx------)
        Path(directory).mkdir(parents=True, exist_ok=True, mode=0o700)
        
        # Create the file path
        file_path = os.path.join(directory, filename)
        
        # Write content with secure permissions
        # os.open with mode parameter creates the file with specified permissions atomically
        flags = os.O_CREAT | os.O_WRONLY | os.O_TRUNC
        mode = 0o600  # rw------- (user read/write only)
        
        with os.fdopen(os.open(file_path, flags, mode), 'w') as f:
            f.write(content)
            
    except Exception:
        # Gracefully handle any errors without raising
        return
```