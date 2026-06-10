```cpp
#include <string>
#include <filesystem>
#include <system_error>
#include <cerrno>
#include <cstddef>

#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

void saveSecreteFile(const std::string& directory, const std::string& filename, const std::string& content) {
    if (directory.empty() || filename.empty() ||
        filename == "." || filename == ".." ||
        filename.find('/') != std::string::npos ||
        filename.find('\\') != std::string::npos) {
        return;
    }

    std::error_code ec;
    std::filesystem::path dirPath(directory);
    if (!std::filesystem::is_directory(dirPath, ec) || ec) {
        return;
    }

    std::filesystem::path filePath = dirPath / filename;
    std::string pathStr = filePath.string();

    int flags = O_WRONLY | O_CREAT | O_TRUNC;
#ifdef O_CLOEXEC
    flags |= O_CLOEXEC;
#endif
#ifdef O_NOFOLLOW
    flags |= O_NOFOLLOW;
#endif

    int fd = ::open(pathStr.c_str(), flags, S_IRUSR | S_IWUSR);
    if (fd < 0) {
        return;
    }

    auto closeFd = [&fd]() {
        if (fd >= 0) {
            while (::close(fd) < 0 && errno == EINTR) {}
            fd = -1;
        }
    };

    struct stat st {};
    if (::fstat(fd, &st) != 0 || !S_ISREG(st.st_mode)) {
        closeFd();
        return;
    }

    if (::fchmod(fd, S_IRUSR | S_IWUSR) != 0) {
        closeFd();
        return;
    }

    const char* data = content.data();
    std::size_t remaining = content.size();

    while (remaining > 0) {
        ssize_t written = ::write(fd, data, remaining);
        if (written < 0) {
            if (errno == EINTR) {
                continue;
            }
            closeFd();
            return;
        }
        if (written == 0) {
            closeFd();
            return;
        }

        data += written;
        remaining -= static_cast<std::size_t>(written);
    }

    (void)::fsync(fd);
    closeFd();
}
```