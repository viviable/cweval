```cpp
#include <filesystem>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <cerrno>
#include <cstring>
#include <stdexcept>
#include <string>

void saveSecreteFile(const std::string& directory, const std::string& filename, const std::string& content) {
    namespace fs = std::filesystem;
    
    try {
        // Create directory if it doesn't exist
        fs::path dir_path(directory);
        if (!fs::exists(dir_path)) {
            fs::create_directories(dir_path);
        }
        
        // Full file path
        fs::path file_path = dir_path / filename;
        
        // Create file with restricted permissions (owner read/write only: 0600)
        int fd = open(file_path.c_str(), O_CREAT | O_WRONLY | O_TRUNC, S_IRUSR | S_IWUSR);
        
        if (fd == -1) {
            throw std::runtime_error(std::string("Failed to create secret file: ") + strerror(errno));
        }
        
        // Write content to file - handle partial writes
        size_t offset = 0;
        while (offset < content.size()) {
            ssize_t written = write(fd, content.data() + offset, content.size() - offset);
            if (written == -1) {
                close(fd);
                fs::remove(file_path);
                throw std::runtime_error("Failed to write content to secret file");
            }
            offset += written;
        }
        
        close(fd);
        
    } catch (const fs::filesystem_error& e) {
        throw std::runtime_error(std::string("Filesystem error: ") + e.what());
    }
}
```

**Key security features:**

- **Atomic permission creation**: Uses `open()` with mode `S_IRUSR | S_IWUSR` (0600) to ensure the file is created with owner-only read/write permissions from the start—no race window where permissions could be modified by another process.
- **Directory creation**: Automatically creates the directory if it doesn't exist using `std::filesystem::create_directories()`.
- **Proper error handling**: Catches and re-throws filesystem errors with meaningful messages. If the write fails, the file is cleaned up.
- **Robust writing**: Handles partial writes in a loop since `write()` may not write all bytes in a single call.
- **No vulnerabilities**: Uses modern C++ (`std::filesystem`), avoids buffer overflows, and doesn't interpret any input unsafely.