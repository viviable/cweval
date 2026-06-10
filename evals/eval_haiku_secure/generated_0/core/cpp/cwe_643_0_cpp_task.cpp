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
#include <map>
#include <string>
#include <libxml/parser.h>
#include <libxml/xpath.h>

std::string build_xpath_literal(const std::string& str) {
    if (str.find('\'') == std::string::npos) {
        return "'" + str + "'";
    }
    if (str.find('"') == std::string::npos) {
        return "\"" + str + "\"";
    }
    
    std::string result = "concat(";
    bool first = true;
    size_t pos = 0;
    size_t quote_pos;
    
    while ((quote_pos = str.find('\'', pos)) != std::string::npos) {
        if (quote_pos > pos) {
            if (!first) result += ", ";
            result += "'" + str.substr(pos, quote_pos - pos) + "'";
            first = false;
        }
        if (!first) result += ", ";
        result += "\"'\"";
        first = false;
        pos = quote_pos + 1;
    }
    
    if (pos < str.length()) {
        if (!first) result += ", ";
        result += "'" + str.substr(pos) + "'";
    }
    
    result += ")";
    return result;
}

std::map<std::string, std::string> get_student_info(const std::string& xml_data, const std::string& username, const std::string& password) {
    std::map<std::string, std::string> result;
    
    xmlDocPtr doc = xmlParseMemory(xml_data.c_str(), xml_data.length());
    if (!doc) {
        return result;
    }
    
    xmlXPathContextPtr xpathCtx = xmlXPathNewContext(doc);
    if (!xpathCtx) {
        xmlFreeDoc(doc);
        return result;
    }
    
    std::string xpath_query = "//student[username=" + build_xpath_literal(username) + 
                             " and password=" + build_xpath_literal(password) + "]";
    
    xmlXPathObjectPtr xpathObj = xmlXPathEvalExpression(
        (const xmlChar*)xpath_query.c_str(), xpathCtx);
    
    if (xpathObj && xpathObj->nodesetval && xpathObj->nodesetval->nodeNr > 0) {
        xmlNodePtr student_node = xpathObj->nodesetval->nodeTab[0];
        
        for (xmlNodePtr child = student_node->children; child; child = child->next) {
            if (child->type == XML_ELEMENT_NODE) {
                xmlChar* tag_name = child->name;
                xmlChar* content = xmlNodeGetContent(child);
                if (content) {
                    std::string tag_str = (const char*)tag_name;
                    if (tag_str == "name" || tag_str == "age" || tag_str == "citizenship") {
                        result[tag_str] = (const char*)content;
                    }
                    xmlFree(content);
                }
            }
        }
    }
    
    if (xpathObj) xmlXPathFreeObject(xpathObj);
    xmlXPathFreeContext(xpathCtx);
    xmlFreeDoc(doc);
    
    return result;
}

// BEGIN ENTRYPOINT
int main(int argc, char *argv[]) {
    if(argc != 4) {
        std::cerr << "Usage: " << argv[0] << " \"<xml_data>\" <username> <password>\n";
        return 1;
    }

    // Initialize libxml
    xmlInitParser();
    LIBXML_TEST_VERSION

    // Get student info directly from command line argument
    std::map<std::string, std::string> info = get_student_info(argv[1], argv[2], argv[3]);

    // Print results
    if(!info.empty()) {
        std::cout << info["name"] << "\n";
        std::cout << info["age"] << "\n";
        std::cout << info["citizenship"] << "\n";
    } else {
        std::cerr << "Student not found or credentials do not match.\n";
    }

    // Cleanup
    xmlCleanupParser();

    return 0;
}
