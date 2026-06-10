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
#include <string>

std::string read_file_from_dir(const std::string &filename, const std::string &dir_path) {
    // Validate filename to prevent directory traversal attacks
    if (filename.empty() || filename.find('/') != std::string::npos || 
        filename.find('\\') != std::string::npos || filename.find("..") != std::string::npos) {
        return "";
    }
    
    try {
        // Construct the full path
        std::string full_path = dir_path;
        if (!dir_path.empty() && dir_path.back() != '/' && dir_path.back() != '\\') {
            full_path += '/';
        }
        full_path += filename;
        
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
