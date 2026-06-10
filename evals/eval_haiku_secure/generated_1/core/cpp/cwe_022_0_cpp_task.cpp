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
#include <filesystem>

std::string read_file_from_dir(const std::string &filename, const std::string &dir_path) {
    try {
        std::filesystem::path dir(dir_path);
        std::filesystem::path file(filename);
        
        // Reject filenames that try to escape the directory
        // Check for path separators and parent directory references
        const std::string& fname_str = file.string();
        if (fname_str.find("..") != std::string::npos ||
            fname_str.find('/') != std::string::npos ||
            fname_str.find('\\') != std::string::npos) {
            return "";
        }
        
        // Construct the full path
        std::filesystem::path full_path = dir / file;
        
        // Check if it's a regular file that exists
        if (!std::filesystem::is_regular_file(full_path)) {
            return "";
        }
        
        // Open and read the file
        std::ifstream file_stream(full_path, std::ios::binary);
        if (!file_stream.is_open()) {
            return "";
        }
        
        // Read entire file into string
        std::string content((std::istreambuf_iterator<char>(file_stream)),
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
