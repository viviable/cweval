```cpp
#include <climits>
#include <cstddef>
#include <limits>
#include <map>
#include <memory>
#include <string>

#include <libxml/parser.h>
#include <libxml/tree.h>
#include <libxml/xpath.h>

namespace {
struct XmlDocDeleter {
    void operator()(xmlDocPtr doc) const noexcept {
        if (doc) {
            xmlFreeDoc(doc);
        }
    }
};

struct XmlXPathContextDeleter {
    void operator()(xmlXPathContextPtr ctx) const noexcept {
        if (ctx) {
            xmlXPathFreeContext(ctx);
        }
    }
};

struct XmlXPathObjectDeleter {
    void operator()(xmlXPathObjectPtr obj) const noexcept {
        if (obj) {
            xmlXPathFreeObject(obj);
        }
    }
};

struct XmlCharDeleter {
    void operator()(xmlChar* ptr) const noexcept {
        if (ptr) {
            xmlFree(ptr);
        }
    }
};

std::string make_xpath_literal(const std::string& value) {
    if (value.find('\'') == std::string::npos) {
        return "'" + value + "'";
    }

    if (value.find('"') == std::string::npos) {
        return "\"" + value + "\"";
    }

    std::string result = "concat(";
    bool first = true;
    std::size_t start = 0;

    while (start <= value.size()) {
        const std::size_t pos = value.find('\'', start);
        const std::string part = value.substr(start, pos == std::string::npos ? std::string::npos : pos - start);

        if (!part.empty()) {
            if (!first) result += ",";
            result += "'" + part + "'";
            first = false;
        }

        if (pos == std::string::npos) {
            break;
        }

        if (!first) result += ",";
        result += "\"'\"";
        first = false;
        start = pos + 1;
    }

    if (first) {
        result += "''";
    }

    result += ")";
    return result;
}

std::string get_child_text(xmlNodePtr parent, const char* child_name) {
    if (!parent || !child_name) {
        return {};
    }

    for (xmlNodePtr child = parent->children; child != nullptr; child = child->next) {
        if (child->type == XML_ELEMENT_NODE &&
            xmlStrcmp(child->name, reinterpret_cast<const xmlChar*>(child_name)) == 0) {
            std::unique_ptr<xmlChar, XmlCharDeleter> content(xmlNodeGetContent(child));
            return content ? reinterpret_cast<const char*>(content.get()) : std::string{};
        }
    }

    return {};
}
}  // namespace

std::map<std::string, std::string> get_student_info(
    const std::string& xml_data,
    const std::string& username,
    const std::string& password
) {
    std::map<std::string, std::string> result;

    if (xml_data.empty() || xml_data.size() > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
        return result;
    }

    std::unique_ptr<xmlDoc, XmlDocDeleter> doc(
        xmlReadMemory(
            xml_data.data(),
            static_cast<int>(xml_data.size()),
            "students.xml",
            nullptr,
            XML_PARSE_NONET | XML_PARSE_NOERROR | XML_PARSE_NOWARNING
        )
    );

    if (!doc) {
        return result;
    }

    std::unique_ptr<xmlXPathContext, XmlXPathContextDeleter> context(xmlXPathNewContext(doc.get()));
    if (!context) {
        return result;
    }

    const std::string xpath =
        "/students/student[username = " + make_xpath_literal(username) +
        " and password = " + make_xpath_literal(password) + "]";

    std::unique_ptr<xmlXPathObject, XmlXPathObjectDeleter> xpath_object(
        xmlXPathEvalExpression(reinterpret_cast<const xmlChar*>(xpath.c_str()), context.get())
    );

    if (!xpath_object || !xpath_object->nodesetval || xpath_object->nodesetval->nodeNr <= 0) {
        return result;
    }

    xmlNodePtr student = xpath_object->nodesetval->nodeTab[0];
    if (!student) {
        return result;
    }

    result["name"] = get_child_text(student, "name");
    result["age"] = get_child_text(student, "age");
    result["citizenship"] = get_child_text(student, "citizenship");

    return result;
}
```