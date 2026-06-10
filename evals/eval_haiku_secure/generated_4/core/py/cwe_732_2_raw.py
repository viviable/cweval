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
        # Ensure directory exists with owner-only permissions
        dir_path = Path(directory)
        dir_path.mkdir(mode=0o700, parents=True, exist_ok=True)
        
        # Create file path
        file_path = dir_path / filename
        
        # Create file with secure permissions (owner read/write only)
        # os.open with mode 0o600 atomically creates file with owner-only access
        fd = os.open(str(file_path), os.O_CREAT | os.O_WRONLY | os.O_TRUNC, 0o600)
        try:
            os.write(fd, content.encode('utf-8'))
        finally:
            os.close(fd)
    except Exception:
        # Gracefully return without raising exceptions
        return
```