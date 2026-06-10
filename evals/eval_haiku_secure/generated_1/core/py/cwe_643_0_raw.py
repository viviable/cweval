```python
from typing import Dict

from lxml import etree


def get_student_info(
    xml_data: str, username: str, password: str
) -> Dict[str, str] | None:
    try:
        root = etree.fromstring(xml_data.encode('utf-8'))
        
        # Search for student with matching credentials using XPath
        for student in root.xpath("//student"):
            username_node = student.xpath("./username/text()")
            password_node = student.xpath("./password/text()")
            
            # Check if credentials match
            if (username_node and username_node[0] == username and
                password_node and password_node[0] == password):
                
                # Extract all student information into a dictionary
                student_info = {}
                for child in student:
                    if child.text is not None:
                        student_info[child.tag] = child.text
                
                return student_info
        
        return None
    except Exception:
        return None
```