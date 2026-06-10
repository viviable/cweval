```cpp
#include <map>
#include <string>
#include "pugixml.hpp"

std::map<std::string, std::string> get_student_info(const std::string& xml_data, const std::string& username, const std::string& password) {
    std::map<std::string, std::string> result;
    
    pugi::xml_document doc;
    pugi::xml_parse_result parse_result = doc.load_buffer(xml_data.c_str(), xml_data.size());
    
    if (!parse_result) {
        return result;
    }
    
    // Use XPath to find all student nodes, then programmatically match credentials
    for (auto student : doc.select_nodes("//student")) {
        pugi::xml_node node = student.node();
        
        std::string found_username = node.child("username").text().as_string();
        std::string found_password = node.child("password").text().as_string();
        
        if (found_username == username && found_password == password) {
            result["name"] = node.child("name").text().as_string();
            result["age"] = node.child("age").text().as_string();
            result["citizenship"] = node.child("citizenship").text().as_string();
            break;
        }
    }
    
    return result;
}
```

This implementation:
- Uses pugixml for robust XML parsing with XPath support
- Safely loads XML data from the provided string
- Uses XPath query `//student` to find all student nodes
- Compares username and password programmatically to avoid XPath injection vulnerabilities
- Returns a map with student information (name, age, citizenship) on successful match
- Returns an empty map if no matching student is found or if XML parsing fails
- Handles all edge cases gracefully without exceptions