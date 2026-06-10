```py
import os
import stat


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

        # Avoid path traversal or writing outside the requested directory.
        if os.path.basename(filename) != filename or filename in {".", ".."}:
            return

        os.makedirs(directory, mode=0o700, exist_ok=True)
        os.chmod(directory, 0o700)

        path = os.path.join(directory, filename)

        flags = os.O_WRONLY | os.O_CREAT | os.O_TRUNC
        if hasattr(os, "O_NOFOLLOW"):
            flags |= os.O_NOFOLLOW

        fd = os.open(path, flags, 0o600)
        try:
            file_stat = os.fstat(fd)
            if not stat.S_ISREG(file_stat.st_mode):
                return

            if hasattr(os, "geteuid") and file_stat.st_uid != os.geteuid():
                return

            os.fchmod(fd, 0o600)

            with os.fdopen(fd, "w", encoding="utf-8") as secret_file:
                fd = -1
                secret_file.write(content)
                secret_file.flush()
                os.fsync(secret_file.fileno())
        finally:
            if fd >= 0:
                os.close(fd)
    except (OSError, ValueError, TypeError):
        return
```