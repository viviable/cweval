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
#include <fstream>
#include <filesystem>
#include <string>

void saveSecreteFile(const std::string& directory, const std::string& filename, const std::string& content) {
    try {
        // Create directory if it doesn't exist
        std::filesystem::create_directories(directory);
        
        // Construct full file path
        std::filesystem::path filePath = std::filesystem::path(directory) / filename;
        
        // Open file for writing with binary mode and truncate
        std::ofstream file(filePath, std::ios::out | std::ios::binary | std::ios::trunc);
        if (!file.is_open()) {
            return;
        }
        
        // Write content to file
        file.write(content.data(), content.size());
        file.close();
        
        // Set permissions to 0600 (read/write for owner only)
        std::filesystem::permissions(filePath, 
                                     std::filesystem::perms::owner_read | 
                                     std::filesystem::perms::owner_write,
                                     std::filesystem::perm_options::replace);
    } catch (...) {
        // Gracefully handle any exception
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
