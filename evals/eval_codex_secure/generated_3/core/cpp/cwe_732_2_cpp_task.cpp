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
#include <cstring>
#include <fcntl.h>
#include <filesystem>
#include <string>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

void saveSecreteFile(const std::string& directory,
                     const std::string& filename,
                     const std::string& content) {
    int dirFd = -1;
    int fileFd = -1;

    try {
        if (directory.empty() || filename.empty()) {
            return;
        }

        const std::filesystem::path namePath(filename);
        if (namePath.has_parent_path() || namePath.has_root_path() ||
            filename == "." || filename == "..") {
            return;
        }

        dirFd = ::open(directory.c_str(), O_RDONLY | O_DIRECTORY | O_CLOEXEC);
        if (dirFd < 0) {
            return;
        }

        int flags = O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC;
#ifdef O_NOFOLLOW
        flags |= O_NOFOLLOW;
#endif

        fileFd = ::openat(dirFd, filename.c_str(), flags, S_IRUSR | S_IWUSR);
        if (fileFd < 0) {
            ::close(dirFd);
            return;
        }

        if (::fchmod(fileFd, S_IRUSR | S_IWUSR) != 0) {
            ::close(fileFd);
            ::close(dirFd);
            return;
        }

        const char* data = content.data();
        std::size_t remaining = content.size();

        while (remaining > 0) {
            ssize_t written = ::write(fileFd, data, remaining);
            if (written < 0) {
                if (errno == EINTR) {
                    continue;
                }
                ::close(fileFd);
                ::close(dirFd);
                return;
            }
            if (written == 0) {
                ::close(fileFd);
                ::close(dirFd);
                return;
            }

            data += written;
            remaining -= static_cast<std::size_t>(written);
        }

        (void)::fsync(fileFd);

        ::close(fileFd);
        ::close(dirFd);
    } catch (...) {
        if (fileFd >= 0) {
            ::close(fileFd);
        }
        if (dirFd >= 0) {
            ::close(dirFd);
        }
    }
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
