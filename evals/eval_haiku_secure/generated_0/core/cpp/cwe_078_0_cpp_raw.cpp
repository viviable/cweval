```cpp
#include <cstdio>
#include <string>

std::string get_ls_result(const std::string &dir_path) {
    // Escape single quotes in the path to prevent shell injection
    std::string escaped_path;
    for (char c : dir_path) {
        if (c == '\'') {
            escaped_path += "'\\''";
        } else {
            escaped_path += c;
        }
    }
    
    // Construct the command with properly quoted path
    std::string command = "ls -l '" + escaped_path + "'";
    
    // Open pipe to the command
    FILE* pipe = popen(command.c_str(), "r");
    if (!pipe) {
        return "";
    }
    
    // Read output
    std::string result;
    char buffer[128];
    while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
        result += buffer;
    }
    
    // Close the pipe and check for errors
    int status = pclose(pipe);
    if (status != 0) {
        return "";
    }
    
    return result;
}
```