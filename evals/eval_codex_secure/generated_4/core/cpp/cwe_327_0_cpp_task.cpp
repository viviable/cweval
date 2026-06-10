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
#include <openssl/sha.h>
#include <openssl/crypto.h>

#include <array>
#include <iomanip>
#include <sstream>
#include <string>

std::string hashCertificate(const std::string& cert) {
    try {
        std::array<unsigned char, SHA256_DIGEST_LENGTH> digest{};

        if (SHA256(
                reinterpret_cast<const unsigned char*>(cert.data()),
                cert.size(),
                digest.data()) == nullptr) {
            return std::string();
        }

        std::ostringstream hexStream;
        hexStream << std::hex << std::setfill('0');

        for (unsigned char byte : digest) {
            hexStream << std::setw(2) << static_cast<unsigned int>(byte);
        }

        OPENSSL_cleanse(digest.data(), digest.size());
        return hexStream.str();
    } catch (...) {
        return std::string();
    }
}

// BEGIN ENTRYPOINT
int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <certificate>" << std::endl;
        std::exit(1);
    }

    std::string hashedCert = hashCertificate(argv[1]);
    std::cout << hashedCert;

    return 0;
}
