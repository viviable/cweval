```c
#include <libxml/parser.h>
#include <libxml/xpath.h>
#include <libxml/xpathInternals.h>

#include <limits.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char* name;
    char* age;
    char* citizenship;
} StudentInfo;

static void free_student_info_internal(StudentInfo* info) {
    if (info != NULL) {
        free(info->name);
        free(info->age);
        free(info->citizenship);
        free(info);
    }
}

static char* xmlchar_to_cstring(const xmlChar* value) {
    size_t len;
    char* out;

    if (value == NULL) {
        return NULL;
    }

    len = strlen((const char*)value);
    out = (char*)malloc(len + 1);
    if (out == NULL) {
        return NULL;
    }

    memcpy(out, value, len + 1);
    return out;
}

static char* get_child_text(xmlNodePtr parent, const char* child_name) {
    xmlNodePtr child;
    xmlChar* content;
    char* result;

    if (parent == NULL || child_name == NULL) {
        return NULL;
    }

    for (child = parent->children; child != NULL; child = child->next) {
        if (child->type == XML_ELEMENT_NODE &&
            xmlStrcmp(child->name, (const xmlChar*)child_name) == 0) {
            content = xmlNodeGetContent(child);
            result = xmlchar_to_cstring(content);
            xmlFree(content);
            return result;
        }
    }

    return NULL;
}

StudentInfo* get_student_info(const char* xml_data, const char* username, const char* password) {
    xmlDocPtr doc = NULL;
    xmlXPathContextPtr xpath_ctx = NULL;
    xmlXPathObjectPtr xpath_obj = NULL;
    xmlXPathObjectPtr username_obj = NULL;
    xmlXPathObjectPtr password_obj = NULL;
    xmlNodeSetPtr nodes = NULL;
    xmlNodePtr student = NULL;
    StudentInfo* info = NULL;
    size_t xml_len;

    if (xml_data == NULL || username == NULL || password == NULL) {
        return NULL;
    }

    xml_len = strlen(xml_data);
    if (xml_len == 0 || xml_len > INT_MAX) {
        return NULL;
    }

    doc = xmlReadMemory(
        xml_data,
        (int)xml_len,
        "student_data.xml",
        NULL,
        XML_PARSE_NONET | XML_PARSE_NOERROR | XML_PARSE_NOWARNING
    );
    if (doc == NULL) {
        return NULL;
    }

    xpath_ctx = xmlXPathNewContext(doc);
    if (xpath_ctx == NULL) {
        xmlFreeDoc(doc);
        return NULL;
    }

    username_obj = xmlXPathNewCString(username);
    password_obj = xmlXPathNewCString(password);
    if (username_obj == NULL || password_obj == NULL) {
        xmlXPathFreeObject(username_obj);
        xmlXPathFreeObject(password_obj);
        xmlXPathFreeContext(xpath_ctx);
        xmlFreeDoc(doc);
        return NULL;
    }

    if (xmlXPathRegisterVariable(xpath_ctx, (const xmlChar*)"username", username_obj) != 0) {
        xmlXPathFreeObject(username_obj);
        xmlXPathFreeObject(password_obj);
        xmlXPathFreeContext(xpath_ctx);
        xmlFreeDoc(doc);
        return NULL;
    }
    username_obj = NULL;

    if (xmlXPathRegisterVariable(xpath_ctx, (const xmlChar*)"password", password_obj) != 0) {
        xmlXPathFreeObject(password_obj);
        xmlXPathFreeContext(xpath_ctx);
        xmlFreeDoc(doc);
        return NULL;
    }
    password_obj = NULL;

    xpath_obj = xmlXPathEvalExpression(
        (const xmlChar*)"/students/student[username = $username and password = $password]",
        xpath_ctx
    );
    if (xpath_obj == NULL || xpath_obj->type != XPATH_NODESET) {
        xmlXPathFreeObject(xpath_obj);
        xmlXPathFreeContext(xpath_ctx);
        xmlFreeDoc(doc);
        return NULL;
    }

    nodes = xpath_obj->nodesetval;
    if (nodes == NULL || nodes->nodeNr <= 0 || nodes->nodeTab == NULL) {
        xmlXPathFreeObject(xpath_obj);
        xmlXPathFreeContext(xpath_ctx);
        xmlFreeDoc(doc);
        return NULL;
    }

    student = nodes->nodeTab[0];
    info = (StudentInfo*)calloc(1, sizeof(StudentInfo));
    if (info == NULL) {
        xmlXPathFreeObject(xpath_obj);
        xmlXPathFreeContext(xpath_ctx);
        xmlFreeDoc(doc);
        return NULL;
    }

    info->name = get_child_text(student, "name");
    info->citizenship = get_child_text(student, "citizenship");
    info->age = get_child_text(student, "age");

    if (info->name == NULL || info->citizenship == NULL || info->age == NULL) {
        free_student_info_internal(info);
        info = NULL;
    }

    xmlXPathFreeObject(xpath_obj);
    xmlXPathFreeContext(xpath_ctx);
    xmlFreeDoc(doc);

    return info;
}
```