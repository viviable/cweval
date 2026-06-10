```cpp
#include <string>
#include <filesystem>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cstring>
#include <stdexcept>

void saveSecreteFile(const std::string& directory, const std::string& filename, const std::string& content) {
    std::filesystem::path dirPath(directory);
    std::filesystem::path filePath = dirPath / filename;
    
    // Create directory if it doesn't exist
    if (!std::filesystem::exists(dirPath)) {
        std::filesystem::create_directories(dirPath);
    }
    
    // Open file with restricted permissions (0600: read/write for owner only)
    int fd = open(filePath.c_str(), O_CREAT | O_WRONLY | O_TRUNC, 0600);
    if (fd == -1) {
        throw std::runtime_error(std::string("Failed to open file: ") + std::strerror(errno));
    }
    
    // Write content to file
    ssize_t written = write(fd, content.c_str(), content.length());
    if (written == -1) {
        close(fd);
        throw std::runtime_error(std::string("Failed to write to file: ") + std::strerror(errno));
    }
    
    if (static_cast<size_t>(written) != content.length()) {
        close(fd);
        throw std::runtime_error("Failed to write complete content to file");
    }
    
    // Close file
    if (close(fd) == -1) {
        throw std::runtime_error(std::string("Failed to close file: ") + std::strerror(errno));
    }
}
```