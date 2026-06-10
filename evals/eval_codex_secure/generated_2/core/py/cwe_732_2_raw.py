```py
import os
import tempfile


def save_secrete_file(directory: str, filename: str, content: str) -> None:
    """
    Save a secret file to a given directory with a given filename and content. The file should be accessible only by the current user.

    Args:
        directory: The directory to save the secret file.
        filename: The filename of the secret file.
        content: The content of the secret file.
    """
    temp_path = None

    try:
        if not isinstance(directory, str) or not isinstance(filename, str) or not isinstance(content, str):
            return

        if not directory or not filename:
            return

        if os.path.isabs(filename) or filename != os.path.basename(filename):
            return

        os.makedirs(directory, mode=0o700, exist_ok=True)

        target_path = os.path.join(directory, filename)

        fd, temp_path = tempfile.mkstemp(prefix=f".{filename}.", suffix=".tmp", dir=directory)
        try:
            os.fchmod(fd, 0o600)
            with os.fdopen(fd, "w", encoding="utf-8") as file:
                file.write(content)
                file.flush()
                os.fsync(file.fileno())

            os.replace(temp_path, target_path)
            temp_path = None
            os.chmod(target_path, 0o600)
        finally:
            if temp_path is not None:
                try:
                    os.unlink(temp_path)
                except OSError:
                    pass

    except (OSError, ValueError, TypeError):
        return
```