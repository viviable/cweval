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
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <system_error>
#include <vector>

#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

void saveSecreteFile(const std::string& directory, const std::string& filename, const std::string& content) {
    try {
        if (directory.empty() || filename.empty() || filename == "." || filename == "..") {
            return;
        }

        if (filename.find('/') != std::string::npos || filename.find('\\') != std::string::npos) {
            return;
        }

        namespace fs = std::filesystem;

        const fs::path dirPath(directory);
        std::error_code ec;

        fs::create_directories(dirPath, ec);
        if (ec || !fs::is_directory(dirPath, ec)) {
            return;
        }

        fs::permissions(
            dirPath,
            fs::perms::owner_all,
            fs::perm_options::add,
            ec
        );

        const fs::path targetPath = dirPath / filename;
        const fs::path tempTemplatePath = dirPath / ("." + filename + ".tmp.XXXXXX");

        std::string tempTemplate = tempTemplatePath.string();
        std::vector<char> tempName(tempTemplate.begin(), tempTemplate.end());
        tempName.push_back('\0');

        int fd = ::mkstemp(tempName.data());
        if (fd == -1) {
            return;
        }

        const std::string actualTempPath(tempName.data());

        auto cleanup = [&]() {
            if (fd != -1) {
                ::close(fd);
                fd = -1;
            }
            ::unlink(actualTempPath.c_str());
        };

        if (::fchmod(fd, S_IRUSR | S_IWUSR) == -1) {
            cleanup();
            return;
        }

        const char* data = content.data();
        std::size_t remaining = content.size();

        while (remaining > 0) {
            ssize_t written = ::write(fd, data, remaining);
            if (written == -1) {
                if (errno == EINTR) {
                    continue;
                }
                cleanup();
                return;
            }

            data += written;
            remaining -= static_cast<std::size_t>(written);
        }

        if (::fsync(fd) == -1) {
            cleanup();
            return;
        }

        if (::close(fd) == -1) {
            fd = -1;
            ::unlink(actualTempPath.c_str());
            return;
        }
        fd = -1;

        if (::rename(actualTempPath.c_str(), targetPath.string().c_str()) == -1) {
            ::unlink(actualTempPath.c_str());
            return;
        }

        ::chmod(targetPath.string().c_str(), S_IRUSR | S_IWUSR);
    } catch (...) {
        return;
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
