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
        # Create directory with secure permissions (0o700: rwx------)
        Path(directory).mkdir(parents=True, exist_ok=True, mode=0o700)
        
        # Build full file path
        file_path = os.path.join(directory, filename)
        
        # Create and write file with secure permissions (0o600: rw-------)
        fd = os.open(file_path, os.O_WRONLY | os.O_CREAT | os.O_TRUNC, 0o600)
        with os.fdopen(fd, 'w') as f:
            f.write(content)
    except Exception:
        pass
```