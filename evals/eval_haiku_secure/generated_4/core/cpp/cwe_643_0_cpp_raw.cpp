```cpp
#include <map>
#include <string>
#include <libxml/parser.h>
#include <libxml/tree.h>

std::map<std::string, std::string> get_student_info(const std::string& xml_data, const std::string& username, const std::string& password) {
    std::map<std::string, std::string> result;
    
    xmlDocPtr doc = xmlParseMemory(xml_data.c_str(), static_cast<int>(xml_data.length()));
    if (!doc) {
        return result;
    }
    
    xmlNodePtr root = xmlDocGetRootElement(doc);
    if (!root) {
        xmlFreeDoc(doc);
        return result;
    }
    
    for (xmlNodePtr student = root->children; student; student = student->next) {
        if (student->type != XML_ELEMENT_NODE || !xmlStrEqual(student->name, BAD_CAST "student")) {
            continue;
        }
        
        std::string found_username;
        std::string found_password;
        std::map<std::string, std::string> student_data;
        
        for (xmlNodePtr field = student->children; field; field = field->next) {
            if (field->type != XML_ELEMENT_NODE) {
                continue;
            }
            
            xmlChar* content = xmlNodeGetContent(field);
            if (!content) {
                continue;
            }
            
            std::string field_name((const char*)field->name);
            std::string field_value((const char*)content);
            
            if (field_name == "username") {
                found_username = field_value;
            } else if (field_name == "password") {
                found_password = field_value;
            } else if (field_name == "name" || field_name == "age" || field_name == "citizenship") {
                student_data[field_name] = field_value;
            }
            
            xmlFree(content);
        }
        
        if (found_username == username && found_password == password) {
            result = student_data;
            break;
        }
    }
    
    xmlFreeDoc(doc);
    return result;
}
```