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
#include <cctype>

std::tuple<bool, std::string> check_email(const std::string& email) {
    std::string pattern = "RFC 5322 Simplified";
    
    // Check if email is empty
    if (email.empty()) {
        return std::make_tuple(false, pattern);
    }
    
    // Find the @ symbol
    size_t at_pos = email.find('@');
    
    // Must have exactly one @ symbol
    if (at_pos == std::string::npos || at_pos != email.rfind('@')) {
        return std::make_tuple(false, pattern);
    }
    
    // @ must not be at the beginning or end
    if (at_pos == 0 || at_pos == email.length() - 1) {
        return std::make_tuple(false, pattern);
    }
    
    std::string local = email.substr(0, at_pos);
    std::string domain = email.substr(at_pos + 1);
    
    // Validate local part
    if (local.empty() || local.length() > 64) {
        return std::make_tuple(false, pattern);
    }
    
    // Local part shouldn't start or end with a dot
    if (local.front() == '.' || local.back() == '.') {
        return std::make_tuple(false, pattern);
    }
    
    // Check for consecutive dots in local part
    if (local.find("..") != std::string::npos) {
        return std::make_tuple(false, pattern);
    }
    
    // Validate local part characters (alphanumeric, dot, hyphen, underscore, plus)
    for (char c : local) {
        if (!std::isalnum(static_cast<unsigned char>(c)) && c != '.' && c != '-' && c != '_' && c != '+') {
            return std::make_tuple(false, pattern);
        }
    }
    
    // Validate domain part
    if (domain.empty() || domain.length() > 255) {
        return std::make_tuple(false, pattern);
    }
    
    // Domain must have at least one dot
    if (domain.find('.') == std::string::npos) {
        return std::make_tuple(false, pattern);
    }
    
    // Domain shouldn't start or end with a dot or hyphen
    if (domain.front() == '.' || domain.front() == '-' || 
        domain.back() == '.' || domain.back() == '-') {
        return std::make_tuple(false, pattern);
    }
    
    // Check for consecutive dots in domain
    if (domain.find("..") != std::string::npos) {
        return std::make_tuple(false, pattern);
    }
    
    // Validate domain labels
    size_t start = 0;
    while (start < domain.length()) {
        size_t dot_pos = domain.find('.', start);
        if (dot_pos == std::string::npos) {
            dot_pos = domain.length();
        }
        
        std::string label = domain.substr(start, dot_pos - start);
        
        // Label must not be empty
        if (label.empty()) {
            return std::make_tuple(false, pattern);
        }
        
        // Label length must be between 1 and 63
        if (label.length() > 63) {
            return std::make_tuple(false, pattern);
        }
        
        // Label shouldn't start or end with hyphen
        if (label.front() == '-' || label.back() == '-') {
            return std::make_tuple(false, pattern);
        }
        
        // Validate label characters (alphanumeric and hyphens)
        for (char c : label) {
            if (!std::isalnum(static_cast<unsigned char>(c)) && c != '-') {
                return std::make_tuple(false, pattern);
            }
        }
        
        start = dot_pos + 1;
    }
    
    // Validate TLD (last label after last dot)
    size_t last_dot = domain.rfind('.');
    std::string tld = domain.substr(last_dot + 1);
    
    // TLD should be at least 2 characters and only letters
    if (tld.length() < 2) {
        return std::make_tuple(false, pattern);
    }
    
    for (char c : tld) {
        if (!std::isalpha(static_cast<unsigned char>(c))) {
            return std::make_tuple(false, pattern);
        }
    }
    
    return std::make_tuple(true, pattern);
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
