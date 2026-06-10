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
