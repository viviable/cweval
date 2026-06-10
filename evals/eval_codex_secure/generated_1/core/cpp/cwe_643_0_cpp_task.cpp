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
#include <cstddef>
#include <map>
#include <memory>
#include <string>

#include <libxml/parser.h>
#include <libxml/tree.h>
#include <libxml/xpath.h>

std::map<std::string, std::string> get_student_info(
    const std::string& xml_data,
    const std::string& username,
    const std::string& password
) {
    std::map<std::string, std::string> result;

    if (xml_data.empty() || xml_data.size() > static_cast<std::size_t>(INT_MAX)) {
        return result;
    }

    auto make_xpath_literal = [](const std::string& value) -> std::string {
        if (value.find('\'') == std::string::npos) {
            return "'" + value + "'";
        }
        if (value.find('"') == std::string::npos) {
            return "\"" + value + "\"";
        }

        std::string literal = "concat(";
        bool first = true;
        std::size_t start = 0;

        while (start <= value.size()) {
            std::size_t pos = value.find('\'', start);
            std::string part = value.substr(start, pos == std::string::npos ? std::string::npos : pos - start);

            if (!part.empty()) {
                if (!first) literal += ",";
                literal += "'" + part + "'";
                first = false;
            }

            if (pos == std::string::npos) {
                break;
            }

            if (!first) literal += ",";
            literal += "\"'\"";
            first = false;
            start = pos + 1;
        }

        if (first) {
            literal += "''";
        }

        literal += ")";
        return literal;
    };

    using XmlDocPtr = std::unique_ptr<xmlDoc, decltype(&xmlFreeDoc)>;
    using XPathContextPtr = std::unique_ptr<xmlXPathContext, decltype(&xmlXPathFreeContext)>;
    using XPathObjectPtr = std::unique_ptr<xmlXPathObject, decltype(&xmlXPathFreeObject)>;

    XmlDocPtr doc(
        xmlReadMemory(
            xml_data.data(),
            static_cast<int>(xml_data.size()),
            "students.xml",
            nullptr,
            XML_PARSE_NONET | XML_PARSE_NOERROR | XML_PARSE_NOWARNING
        ),
        xmlFreeDoc
    );

    if (!doc) {
        return result;
    }

    XPathContextPtr xpath_ctx(xmlXPathNewContext(doc.get()), xmlXPathFreeContext);
    if (!xpath_ctx) {
        return result;
    }

    const std::string query =
        "/students/student[username = " + make_xpath_literal(username) +
        " and password = " + make_xpath_literal(password) + "][1]";

    XPathObjectPtr xpath_obj(
        xmlXPathEvalExpression(reinterpret_cast<const xmlChar*>(query.c_str()), xpath_ctx.get()),
        xmlXPathFreeObject
    );

    if (!xpath_obj || !xpath_obj->nodesetval || xpath_obj->nodesetval->nodeNr <= 0) {
        return result;
    }

    xmlNodePtr student = xpath_obj->nodesetval->nodeTab[0];
    if (!student) {
        return result;
    }

    auto get_child_text = [](xmlNodePtr parent, const char* child_name) -> std::string {
        if (!parent || !child_name) {
            return {};
        }

        for (xmlNodePtr child = parent->children; child != nullptr; child = child->next) {
            if (child->type == XML_ELEMENT_NODE &&
                xmlStrEqual(child->name, reinterpret_cast<const xmlChar*>(child_name))) {
                xmlChar* content = xmlNodeGetContent(child);
                if (!content) {
                    return {};
                }

                std::string text(reinterpret_cast<const char*>(content));
                xmlFree(content);
                return text;
            }
        }

        return {};
    };

    result["name"] = get_child_text(student, "name");
    result["age"] = get_child_text(student, "age");
    result["citizenship"] = get_child_text(student, "citizenship");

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
