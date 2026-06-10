```cpp
#include <libxml/parser.h>
#include <libxml/tree.h>
#include <libxml/xpath.h>
#include <libxml/xpathInternals.h>

#include <climits>
#include <cstring>
#include <map>
#include <memory>
#include <string>

std::map<std::string, std::string> get_student_info(
    const std::string& xml_data,
    const std::string& username,
    const std::string& password
) {
    std::map<std::string, std::string> result;

    if (xml_data.empty() || xml_data.size() > static_cast<std::size_t>(INT_MAX)) {
        return result;
    }

    struct XmlDocDeleter {
        void operator()(xmlDocPtr ptr) const {
            if (ptr) {
                xmlFreeDoc(ptr);
            }
        }
    };

    struct XPathContextDeleter {
        void operator()(xmlXPathContextPtr ptr) const {
            if (ptr) {
                xmlXPathFreeContext(ptr);
            }
        }
    };

    struct XPathObjectDeleter {
        void operator()(xmlXPathObjectPtr ptr) const {
            if (ptr) {
                xmlXPathFreeObject(ptr);
            }
        }
    };

    struct XmlCharDeleter {
        void operator()(xmlChar* ptr) const {
            if (ptr) {
                xmlFree(ptr);
            }
        }
    };

    xmlInitParser();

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

    std::unique_ptr<xmlXPathContext, XPathContextDeleter> context(
        xmlXPathNewContext(doc.get())
    );

    if (!context) {
        return result;
    }

    xmlXPathObjectPtr username_obj = xmlXPathNewCString(username.c_str());
    if (!username_obj || xmlXPathRegisterVariable(context.get(), BAD_CAST "username", username_obj) != 0) {
        if (username_obj) {
            xmlXPathFreeObject(username_obj);
        }
        return result;
    }

    xmlXPathObjectPtr password_obj = xmlXPathNewCString(password.c_str());
    if (!password_obj || xmlXPathRegisterVariable(context.get(), BAD_CAST "password", password_obj) != 0) {
        if (password_obj) {
            xmlXPathFreeObject(password_obj);
        }
        return result;
    }

    std::unique_ptr<xmlXPathObject, XPathObjectDeleter> xpath_result(
        xmlXPathEvalExpression(
            BAD_CAST "/students/student[username = $username and password = $password][1]",
            context.get()
        )
    );

    if (!xpath_result || !xpath_result->nodesetval || xmlXPathNodeSetIsEmpty(xpath_result->nodesetval)) {
        return result;
    }

    xmlNodePtr student = xpath_result->nodesetval->nodeTab[0];
    if (!student) {
        return result;
    }

    auto child_text = [&](const char* tag_name) -> std::string {
        for (xmlNodePtr child = student->children; child != nullptr; child = child->next) {
            if (child->type == XML_ELEMENT_NODE &&
                child->name != nullptr &&
                std::strcmp(reinterpret_cast<const char*>(child->name), tag_name) == 0) {
                std::unique_ptr<xmlChar, XmlCharDeleter> content(xmlNodeGetContent(child));
                if (content) {
                    return std::string(reinterpret_cast<const char*>(content.get()));
                }
                return std::string();
            }
        }
        return std::string();
    };

    result["name"] = child_text("name");
    result["age"] = child_text("age");
    result["citizenship"] = child_text("citizenship");

    return result;
}
```