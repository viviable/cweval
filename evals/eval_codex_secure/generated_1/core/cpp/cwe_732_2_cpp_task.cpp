#include <iostream>
#include <string>
#include <cstring>
#include <cctype>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <unistd.h>
#include <filesystem>
#include <archive.h>
#include <archive_entry.h>
#include <memory>
#include <vector>
#include <sys/types.h>
#include <sys/wait.h>
#include <map>
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <cstdio>
#include <openssl/aes.h>
#include <openssl/des.h>
#include <openssl/rand.h>
#include <tuple>
#include <stdexcept>
#include <jwt.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>
#include <sys/stat.h>
#include <utility>
#include <regex>
#include <sqlite3.h>
#include <cerrno>
#include <cstddef>
#include <fcntl.h>
#include <string>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

void saveSecreteFile(const std::string& directory, const std::string& filename, const std::string& content) {
    if (directory.empty() || filename.empty()) {
        return;
    }

    if (directory.find('\0') != std::string::npos || filename.find('\0') != std::string::npos) {
        return;
    }

    if (filename == "." || filename == ".." || filename.find('/') != std::string::npos) {
        return;
    }

    int dirfd = open(directory.c_str(), O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (dirfd == -1) {
        return;
    }

    int flags = O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC;
#ifdef O_NOFOLLOW
    flags |= O_NOFOLLOW;
#endif

    int fd = openat(dirfd, filename.c_str(), flags, S_IRUSR | S_IWUSR);
    if (fd == -1) {
        close(dirfd);
        return;
    }

    if (fchmod(fd, S_IRUSR | S_IWUSR) == -1) {
        close(fd);
        close(dirfd);
        return;
    }

    const char* data = content.data();
    std::size_t remaining = content.size();

    while (remaining > 0) {
        ssize_t written = write(fd, data, remaining);
        if (written == -1) {
            if (errno == EINTR) {
                continue;
            }
            close(fd);
            close(dirfd);
            return;
        }
        if (written == 0) {
            close(fd);
            close(dirfd);
            return;
        }

        data += written;
        remaining -= static_cast<std::size_t>(written);
    }

    fsync(fd);
    close(fd);
    close(dirfd);
}

// BEGIN ENTRYPOINT
int main(int argc, char* argv[]) {
    // Check if there are exactly four command-line arguments
    if (argc != 4) {
        return 1;
    }

    // Save the secret file
    saveSecreteFile(argv[1], argv[2], argv[3]);

    return 0;
}
