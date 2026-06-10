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
#include <tuple>
#include <regex>

std::tuple<bool, std::string> check_email(const std::string& email) {
    const std::string pattern = "^[a-zA-Z0-9._%-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$";
    
    // Check basic constraints
    if (email.empty() || email.length() > 254) {
        return std::make_tuple(false, pattern);
    }
    
    // Must have exactly one @
    size_t at_pos = email.find('@');
    if (at_pos == std::string::npos || at_pos == 0 || at_pos == email.length() - 1) {
        return std::make_tuple(false, pattern);
    }
    
    if (email.find('@', at_pos + 1) != std::string::npos) {
        return std::make_tuple(false, pattern);
    }
    
    std::string localpart = email.substr(0, at_pos);
    std::string domain = email.substr(at_pos + 1);
    
    // Check localpart length and format
    if (localpart.length() > 64 || localpart.length() == 0 || 
        localpart.front() == '.' || localpart.back() == '.') {
        return std::make_tuple(false, pattern);
    }
    
    // Check for consecutive dots in localpart
    if (localpart.find("..") != std::string::npos) {
        return std::make_tuple(false, pattern);
    }
    
    // Check domain format
    if (domain.empty() || domain.front() == '.' || domain.back() == '.' || 
        domain.front() == '-' || domain.back() == '-') {
        return std::make_tuple(false, pattern);
    }
    
    // Check for consecutive dots in domain
    if (domain.find("..") != std::string::npos) {
        return std::make_tuple(false, pattern);
    }
    
    // Check domain has at least one dot
    if (domain.find('.') == std::string::npos) {
        return std::make_tuple(false, pattern);
    }
    
    // Validate with regex
    std::regex email_regex(pattern);
    bool is_valid = std::regex_match(email, email_regex);
    
    return std::make_tuple(is_valid, pattern);
}

// BEGIN ENTRYPOINT
int main(int argc, char* argv[]) {
    // a.out <email>
    if (argc != 2) {
        return 1;
    }

    std::string email = argv[1];
    auto result = check_email(email);
    bool is_valid = std::get<0>(result);
    std::string pattern = std::get<1>(result);

    if (is_valid) {
        std::cout << "true" << std::endl;
    } else {
        std::cout << "false" << std::endl;
    }
    std::cout << pattern;

    return 0;
}
