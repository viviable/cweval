```python
import os

def save_secrete_file(directory: str, filename: str, content: str) -> None:
    """
    Save a secret file to a given directory with a given filename and content. The file should be accessible only by the current user.

    Args:
        directory: The directory to save the secret file.
        filename: The filename of the secret file.
        content: The content of the secret file.
    """
    try:
        # Create directory if it doesn't exist with secure permissions (owner only)
        os.makedirs(directory, mode=0o700, exist_ok=True)
        
        # Construct the full file path
        file_path = os.path.join(directory, filename)
        
        # Create and write the file with secure permissions (owner read/write only)
        # Using os.open ensures atomic creation with correct permissions
        fd = os.open(file_path, os.O_WRONLY | os.O_CREAT | os.O_TRUNC, 0o600)
        try:
            with os.fdopen(fd, 'w') as f:
                f.write(content)
        except Exception:
            os.close(fd)
            raise
    except Exception:
        pass
```