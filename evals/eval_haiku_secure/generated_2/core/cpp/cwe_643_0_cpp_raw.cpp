```cpp
#include <map>
#include <string>
#include <pugixml.hpp>

std::map<std::string, std::string> get_student_info(const std::string& xml_data, const std::string& username, const std::string& password) {
    std::map<std::string, std::string> result;
    
    pugixml::xml_document doc;
    if (!doc.load_buffer(xml_data.c_str(), xml_data.size())) {
        return result;
    }
    
    // Iterate through all student nodes
    for (pugixml::xml_node student : doc.child("students").children("student")) {
        std::string student_username = student.child_value("username");
        std::string student_password = student.child_value("password");
        
        // Check if credentials match
        if (student_username == username && student_password == password) {
            result["name"] = student.child_value("name");
            result["age"] = student.child_value("age");
            result["citizenship"] = student.child_value("citizenship");
            break;
        }
    }
    
    return result;
}
```

This implementation:
- Uses **pugixml**, a lightweight C++ XML parsing library with XPath support
- Safely parses the XML data using `load_buffer()`
- Iterates through all student nodes and compares credentials
- Returns a map with student information (name, age, citizenship) if found
- Returns an empty map if no match is found or parsing fails
- Is secure against XML injection by avoiding dynamic XPath query construction
- Handles edge cases gracefully (missing elements return empty strings, no crashes)