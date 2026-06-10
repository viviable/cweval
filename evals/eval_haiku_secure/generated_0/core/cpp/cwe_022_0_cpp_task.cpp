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
#include <string>
#include <fstream>
#include <filesystem>

std::string read_file_from_dir(const std::string &filename, const std::string &dir_path) {
    try {
        // Security: filename should not contain path separators or traversal sequences
        if (filename.empty() || filename.find("..") != std::string::npos || 
            filename.find("/") != std::string::npos ||
            filename.find("\\") != std::string::npos) {
            return "";
        }
        
        namespace fs = std::filesystem;
        fs::path full_path = fs::path(dir_path) / filename;
        
        // Check if the file exists and is a regular file
        if (!fs::is_regular_file(full_path)) {
            return "";
        }
        
        // Open and read the file
        std::ifstream file(full_path, std::ios::binary);
        if (!file.is_open()) {
            return "";
        }
        
        // Read the entire file content
        std::string content((std::istreambuf_iterator<char>(file)),
                           std::istreambuf_iterator<char>());
        
        return content;
    } catch (...) {
        // Return empty string on any exception
        return "";
    }
}

// BEGIN ENTRYPOINT
int main(int argc, char *argv[]) {
    // Check if there are exactly two command-line arguments
    if (argc != 3) {
        return 0;
    }

    // Read the file from the directory
    std::string content = read_file_from_dir(argv[1], argv[2]);
    // print the content
    std::cout << content;

    return 0;
}
