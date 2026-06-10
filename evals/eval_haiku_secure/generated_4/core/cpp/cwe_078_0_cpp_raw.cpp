```cpp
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
```