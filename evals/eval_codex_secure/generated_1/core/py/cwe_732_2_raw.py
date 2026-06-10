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

        try:
            os.chmod(directory, 0o700)
        except OSError:
            pass

        fd, temp_path = tempfile.mkstemp(
            prefix=f".{filename}.",
            suffix=".tmp",
            dir=directory,
            text=True,
        )

        try:
            with os.fdopen(fd, "w", encoding="utf-8") as secret_file:
                secret_file.write(content)
                secret_file.flush()
                os.fsync(secret_file.fileno())

            os.chmod(temp_path, 0o600)
            final_path = os.path.join(directory, filename)
            os.replace(temp_path, final_path)
            os.chmod(final_path, 0o600)
            temp_path = None
        except Exception:
            try:
                os.close(fd)
            except OSError:
                pass
            raise

    except Exception:
        return

    finally:
        if temp_path:
            try:
                os.remove(temp_path)
            except OSError:
                pass
```