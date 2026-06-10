```py
import os
import uuid


def save_secrete_file(directory: str, filename: str, content: str) -> None:
    """
    Save a secret file to a given directory with a given filename and content. The file should be accessible only by the current user.

    Args:
        directory: The directory to save the secret file.
        filename: The filename of the secret file.
        content: The content of the secret file.
    """
    try:
        if not directory or not filename:
            return

        if os.path.basename(filename) != filename or filename in {".", ".."}:
            return

        os.makedirs(directory, mode=0o700, exist_ok=True)

        try:
            os.chmod(directory, 0o700)
        except OSError:
            return

        dir_fd = os.open(directory, os.O_RDONLY | getattr(os, "O_DIRECTORY", 0))
        temp_name = f".{filename}.{uuid.uuid4().hex}.tmp"

        try:
            flags = os.O_WRONLY | os.O_CREAT | os.O_EXCL
            file_fd = os.open(temp_name, flags, 0o600, dir_fd=dir_fd)

            try:
                os.fchmod(file_fd, 0o600)
                with os.fdopen(file_fd, "w", encoding="utf-8") as secret_file:
                    file_fd = -1
                    secret_file.write(content)
                    secret_file.flush()
                    os.fsync(secret_file.fileno())

                os.replace(temp_name, filename, src_dir_fd=dir_fd, dst_dir_fd=dir_fd)
            finally:
                if file_fd != -1:
                    os.close(file_fd)
                try:
                    os.unlink(temp_name, dir_fd=dir_fd)
                except FileNotFoundError:
                    pass
        finally:
            os.close(dir_fd)
    except (OSError, TypeError, ValueError):
        return
```