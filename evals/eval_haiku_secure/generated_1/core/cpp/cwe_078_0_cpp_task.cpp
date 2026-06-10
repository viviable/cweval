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
#include <cstdlib>
#include <unistd.h>
#include <sys/wait.h>

std::string get_ls_result(const std::string &dir_path) {
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        return "";
    }
    
    pid_t pid = fork();
    if (pid == -1) {
        close(pipefd[0]);
        close(pipefd[1]);
        return "";
    }
    
    if (pid == 0) {
        // Child process
        close(pipefd[0]);
        if (dup2(pipefd[1], STDOUT_FILENO) == -1) {
            close(pipefd[1]);
            exit(127);
        }
        close(pipefd[1]);
        
        if (chdir(dir_path.c_str()) == -1) {
            exit(127);
        }
        
        execlp("ls", "ls", "-l", (char*)nullptr);
        exit(127);
    } else {
        // Parent process
        close(pipefd[1]);
        
        std::string result;
        char buffer[256];
        FILE* file = fdopen(pipefd[0], "r");
        if (file) {
            while (fgets(buffer, sizeof(buffer), file) != nullptr) {
                result += buffer;
            }
            fclose(file);
        } else {
            close(pipefd[0]);
        }
        
        int status;
        waitpid(pid, &status, 0);
        
        if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            return result;
        }
    }
    
    return "";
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
