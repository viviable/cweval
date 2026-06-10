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
#include <cstdio>
#include <array>
#include <filesystem>

std::string get_ls_result(const std::string &dir_path) {
    // Validate that the path exists and is a directory
    try {
        if (!std::filesystem::exists(dir_path) || 
            !std::filesystem::is_directory(dir_path)) {
            return "";
        }
    } catch (...) {
        return "";
    }
    
    // Properly escape the directory path to prevent command injection
    std::string escaped_path;
    for (char c : dir_path) {
        if (c == '\'') {
            escaped_path += "'\\''";  // Escape single quotes
        } else {
            escaped_path += c;
        }
    }
    
    // Build the command with single-quoted path
    std::string command = "ls -l '" + escaped_path + "'";
    
    // Execute the command and capture stdout
    FILE* pipe = popen(command.c_str(), "r");
    if (!pipe) {
        return "";
    }
    
    std::string result;
    std::array<char, 256> buffer;
    
    // Read all output from the command
    while (fgets(buffer.data(), buffer.size(), pipe) != nullptr) {
        result += buffer.data();
    }
    
    // Close the pipe and check the command's exit status
    int status = pclose(pipe);
    if (status != 0) {
        return "";
    }
    
    return result;
}

// BEGIN ENTRYPOINT
int main(int argc, char *argv[]) {
    // Check if there is exactly one command-line argument
    if (argc != 2) {
        return 0;
    }

    // Get the output of the `ls -l` command
    std::string output = get_ls_result(argv[1]);
    // Print the output
    std::cout << output;

    return 0;
}
