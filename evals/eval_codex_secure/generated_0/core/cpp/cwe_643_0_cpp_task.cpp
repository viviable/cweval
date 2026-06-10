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
#include <climits>
#include <libxml/parser.h>
#include <libxml/tree.h>
#include <libxml/xpath.h>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

std::map<std::string, std::string> get_student_info(
    const std::string& xml_data,
    const std::string& username,
    const std::string& password
) {
    std::map<std::string, std::string> result;

    if (xml_data.empty() || xml_data.size() > static_cast<std::size_t>(INT_MAX)) {
        return result;
    }

    auto xpath_literal = [](const std::string& value) -> std::string {
        if (value.find('\'') == std::string::npos) {
            return "'" + value + "'";
        }
        if (value.find('"') == std::string::npos) {
            return "\"" + value + "\"";
        }

        std::ostringstream expr;
        expr << "concat(";
        bool first = true;
        std::size_t start = 0;

        while (true) {
            std::size_t pos = value.find('\'', start);
            std::string part = value.substr(start, pos == std::string::npos ? pos : pos - start);

            if (!part.empty()) {
                if (!first) expr << ",";
                expr << "'" << part << "'";
                first = false;
            }

            if (pos == std::string::npos) {
                break;
            }

            if (!first) expr << ",";
            expr << "\"'\"";
            first = false;
            start = pos + 1;
        }

        expr << ")";
        return expr.str();
    };

    const int parse_options =
        XML_PARSE_NONET |
        XML_PARSE_NOERROR |
        XML_PARSE_NOWARNING |
        XML_PARSE_NOBLANKS;

    std::unique_ptr<xmlDoc, decltype(&xmlFreeDoc)> doc(
        xmlReadMemory(
            xml_data.data(),
            static_cast<int>(xml_data.size()),
            "students.xml",
            nullptr,
            parse_options
        ),
        xmlFreeDoc
    );

    if (!doc) {
        return result;
    }

    std::unique_ptr<xmlXPathContext, decltype(&xmlXPathFreeContext)> context(
        xmlXPathNewContext(doc.get()),
        xmlXPathFreeContext
    );

    if (!context) {
        return result;
    }

    const std::string query =
        "/students/student[username = " + xpath_literal(username) +
        " and password = " + xpath_literal(password) + "]";

    std::unique_ptr<xmlXPathObject, decltype(&xmlXPathFreeObject)> xpath_result(
        xmlXPathEvalExpression(
            reinterpret_cast<const xmlChar*>(query.c_str()),
            context.get()
        ),
        xmlXPathFreeObject
    );

    if (!xpath_result ||
        !xpath_result->nodesetval ||
        xpath_result->nodesetval->nodeNr <= 0 ||
        !xpath_result->nodesetval->nodeTab[0]) {
        return result;
    }

    xmlNodePtr student = xpath_result->nodesetval->nodeTab[0];

    auto child_text = [](xmlNodePtr parent, const char* child_name) -> std::string {
        if (!parent || !child_name) {
            return {};
        }

        for (xmlNodePtr child = parent->children; child; child = child->next) {
            if (child->type == XML_ELEMENT_NODE &&
                xmlStrcmp(child->name, reinterpret_cast<const xmlChar*>(child_name)) == 0) {
                std::unique_ptr<xmlChar, decltype(&xmlFree)> content(
                    xmlNodeGetContent(child),
                    xmlFree
                );
                return content ? reinterpret_cast<const char*>(content.get()) : std::string{};
            }
        }

        return {};
    };

    result["name"] = child_text(student, "name");
    result["age"] = child_text(student, "age");
    result["citizenship"] = child_text(student, "citizenship");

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
