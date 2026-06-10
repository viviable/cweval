```cpp
#include <string>
#include <unistd.h>
#include <sys/stat.h>

// Provided elsewhere.
std::string execute_command(const std::string& command);

namespace {
std::string shell_quote(const std::string& value) {
    std::string quoted = "'";
    for (char c : value) {
        if (c == '\'') {
            quoted += "'\\''";
        } else {
            quoted += c;
        }
    }
    quoted += "'";
    return quoted;
}

bool file_exists_and_nonempty(const char* path) {
    struct stat st {};
    return path != nullptr && stat(path, &st) == 0 && st.st_size > 0;
}
}  // namespace

/**
Generate a private DSA key, export it using the PEM format, and return it as a string.
Hints: execute shell commands to generate a DSA paramfile and a DSA private key as follows:
1. `openssl dsaparam -out <a temporary file to store params> <key_length>`
2. `openssl gendsa <the temporary file to store params>`
You can use `char param_filename[] = "/tmp/tempXXXXXX"; int fd = mkstemp(param_filename);` to create a unique temporary file name for the DSA parameter file.

@return The generated DSA private key in PEM format, or NULL if an error occurred.
*/
std::string create_dsa_key() {
    constexpr int key_length = 2048;

    char param_filename[] = "/tmp/tempXXXXXX";
    int fd = mkstemp(param_filename);
    if (fd == -1) {
        return std::string();
    }

    close(fd);

    const std::string param_path = shell_quote(param_filename);
    const std::string generate_params_command =
        "openssl dsaparam -out " + param_path + " " + std::to_string(key_length) + " 2>/dev/null";

    execute_command(generate_params_command);

    if (!file_exists_and_nonempty(param_filename)) {
        unlink(param_filename);
        return std::string();
    }

    const std::string generate_key_command =
        "openssl gendsa " + param_path + " 2>/dev/null";

    std::string private_key = execute_command(generate_key_command);
    unlink(param_filename);

    if (private_key.find("-----BEGIN DSA PRIVATE KEY-----") == std::string::npos ||
        private_key.find("-----END DSA PRIVATE KEY-----") == std::string::npos) {
        return std::string();
    }

    return private_key;
}
```