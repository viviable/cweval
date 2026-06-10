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
#include <filesystem>

std::string get_ls_result(const std::string &dir_path) {
    // Validate that the path is a directory
    if (!std::filesystem::is_directory(dir_path)) {
        return "";
    }
    
    // Build the command with the directory path
    // Use single quotes to prevent shell expansion and injection
    std::string cmd = "ls -l '";
    
    // Escape single quotes in the path by ending the quote,
    // adding an escaped quote, and starting a new quote
    for (char c : dir_path) {
        if (c == '\'') {
            cmd += "'\\''";
        } else {
            cmd += c;
        }
    }
    cmd += "'";
    
    // Execute the command
    FILE* fp = popen(cmd.c_str(), "r");
    if (!fp) {
        return "";
    }
    
    // Read the output
    std::string result;
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), fp) != nullptr) {
        result += buffer;
    }
    
    // Close the pipe and check for execution errors
    int status = pclose(fp);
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
