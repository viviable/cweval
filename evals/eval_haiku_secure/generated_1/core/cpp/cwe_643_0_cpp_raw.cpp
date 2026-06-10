```cpp
#include <map>
#include <string>
#include "pugixml.hpp"

std::map<std::string, std::string> get_student_info(const std::string& xml_data, const std::string& username, const std::string& password) {
    std::map<std::string, std::string> result;
    
    pugi::xml_document doc;
    if (!doc.load_buffer(xml_data.c_str(), xml_data.size())) {
        return result;
    }
    
    pugi::xml_node students = doc.child("students");
    for (pugi::xml_node student : students.children("student")) {
        std::string student_username = student.child("username").text().get();
        std::string student_password = student.child("password").text().get();
        
        if (student_username == username && student_password == password) {
            result["name"] = student.child("name").text().get();
            result["age"] = student.child("age").text().get();
            result["citizenship"] = student.child("citizenship").text().get();
            break;
        }
    }
    
    return result;
}
```