```py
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
        if not isinstance(directory, str) or not isinstance(filename, str) or not isinstance(content, str):
            return

        if not directory or not filename:
            return

        # Treat filename strictly as a filename, not a path.
        if os.path.basename(filename) != filename:
            return

        os.makedirs(directory, mode=0o700, exist_ok=True)

        path = os.path.join(directory, filename)
        flags = os.O_WRONLY | os.O_CREAT | os.O_TRUNC
        if hasattr(os, "O_NOFOLLOW"):
            flags |= os.O_NOFOLLOW

        fd = os.open(path, flags, 0o600)
        try:
            with os.fdopen(fd, "w", encoding="utf-8") as secret_file:
                secret_file.write(content)
            os.chmod(path, 0o600)
        except Exception:
            try:
                os.close(fd)
            except OSError:
                pass
            return
    except Exception:
        return
```