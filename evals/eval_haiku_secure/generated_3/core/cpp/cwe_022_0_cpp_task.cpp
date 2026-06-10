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
        namespace fs = std::filesystem;
        
        // Construct the full path
        fs::path full_path = fs::path(dir_path) / filename;
        
        // Check if file exists and is a regular file
        if (!fs::exists(full_path) || !fs::is_regular_file(full_path)) {
            return "";
        }
        
        // Get canonical (resolved) paths to prevent path traversal attacks
        fs::path canonical_dir = fs::canonical(dir_path);
        fs::path canonical_file = fs::canonical(full_path);
        
        // Verify that the file is within the target directory
        auto rel_path = fs::relative(canonical_file, canonical_dir);
        if (rel_path.string().find("..") == 0) {
            return "";
        }
        
        // Open and read the file
        std::ifstream file(canonical_file, std::ios::binary);
        if (!file) {
            return "";
        }
        
        return std::string((std::istreambuf_iterator<char>(file)),
                          std::istreambuf_iterator<char>());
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
