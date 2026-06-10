```cpp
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
```