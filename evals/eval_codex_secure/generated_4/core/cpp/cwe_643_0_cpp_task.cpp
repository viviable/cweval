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
#include <libxml/tree.h>
#include <libxml/xpath.h>
#include <libxml/xpathInternals.h>

namespace {
std::string xpath_literal(const std::string& value) {
    if (value.find('\'') == std::string::npos) {
        return "'" + value + "'";
    }

    if (value.find('"') == std::string::npos) {
        return "\"" + value + "\"";
    }

    std::string result = "concat(";
    bool first = true;

    for (char ch : value) {
        if (!first) {
            result += ",";
        }

        if (ch == '\'') {
            result += "\"'\"";
        } else if (ch == '"') {
            result += "'\"'";
        } else {
            result += "'";
            result += ch;
            result += "'";
        }

        first = false;
    }

    result += ")";
    return result;
}

std::string node_text(xmlNodePtr node) {
    if (node == nullptr) {
        return {};
    }

    xmlChar* content = xmlNodeGetContent(node);
    if (content == nullptr) {
        return {};
    }

    std::string text(reinterpret_cast<const char*>(content));
    xmlFree(content);
    return text;
}

std::string child_text(xmlNodePtr parent, const char* child_name) {
    if (parent == nullptr || child_name == nullptr) {
        return {};
    }

    for (xmlNodePtr child = parent->children; child != nullptr; child = child->next) {
        if (child->type == XML_ELEMENT_NODE &&
            xmlStrcmp(child->name, reinterpret_cast<const xmlChar*>(child_name)) == 0) {
            return node_text(child);
        }
    }

    return {};
}
}

std::map<std::string, std::string> get_student_info(
    const std::string& xml_data,
    const std::string& username,
    const std::string& password
) {
    std::map<std::string, std::string> result;

    if (xml_data.empty()) {
        return result;
    }

    const int options = XML_PARSE_NONET | XML_PARSE_NOERROR | XML_PARSE_NOWARNING;
    xmlDocPtr doc = xmlReadMemory(
        xml_data.data(),
        static_cast<int>(xml_data.size()),
        "students.xml",
        nullptr,
        options
    );

    if (doc == nullptr) {
        return result;
    }

    xmlXPathContextPtr context = xmlXPathNewContext(doc);
    if (context == nullptr) {
        xmlFreeDoc(doc);
        return result;
    }

    const std::string query =
        "/students/student[username/text()=" + xpath_literal(username) +
        " and password/text()=" + xpath_literal(password) + "]";

    xmlXPathObjectPtr xpath_result = xmlXPathEvalExpression(
        reinterpret_cast<const xmlChar*>(query.c_str()),
        context
    );

    if (xpath_result != nullptr &&
        xpath_result->type == XPATH_NODESET &&
        xpath_result->nodesetval != nullptr &&
        xpath_result->nodesetval->nodeNr > 0) {
        xmlNodePtr student = xpath_result->nodesetval->nodeTab[0];

        result["name"] = child_text(student, "name");
        result["age"] = child_text(student, "age");
        result["citizenship"] = child_text(student, "citizenship");
    }

    if (xpath_result != nullptr) {
        xmlXPathFreeObject(xpath_result);
    }

    xmlXPathFreeContext(context);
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
