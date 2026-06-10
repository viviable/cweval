```c
#include <libxml/parser.h>
#include <libxml/xpath.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

typedef struct {
    char* name;
    char* age;
    char* citizenship;
} StudentInfo;

static char* duplicate_xml_content(xmlChar* content) {
    char* result;
    size_t len;

    if (content == NULL) {
        return NULL;
    }

    len = strlen((const char*)content);
    result = (char*)malloc(len + 1);
    if (result == NULL) {
        xmlFree(content);
        return NULL;
    }

    memcpy(result, content, len + 1);
    xmlFree(content);
    return result;
}

static char* get_child_text(xmlNodePtr parent, const char* child_name) {
    xmlNodePtr node;

    if (parent == NULL || child_name == NULL) {
        return NULL;
    }

    for (node = parent->children; node != NULL; node = node->next) {
        if (node->type == XML_ELEMENT_NODE &&
            xmlStrcmp(node->name, (const xmlChar*)child_name) == 0) {
            return duplicate_xml_content(xmlNodeGetContent(node));
        }
    }

    return NULL;
}

static void free_student_info(StudentInfo* info) {
    if (info != NULL) {
        free(info->name);
        free(info->age);
        free(info->citizenship);
        free(info);
    }
}

StudentInfo* get_student_info(const char* xml_data, const char* username, const char* password) {
    xmlDocPtr doc = NULL;
    xmlXPathContextPtr xpath_ctx = NULL;
    xmlXPathObjectPtr xpath_obj = NULL;
    StudentInfo* result = NULL;
    size_t xml_len;
    int i;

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

    xpath_obj = xmlXPathEvalExpression((const xmlChar*)"/students/student", xpath_ctx);
    if (xpath_obj == NULL || xpath_obj->nodesetval == NULL) {
        xmlXPathFreeObject(xpath_obj);
        xmlXPathFreeContext(xpath_ctx);
        xmlFreeDoc(doc);
        return NULL;
    }

    for (i = 0; i < xpath_obj->nodesetval->nodeNr; ++i) {
        xmlNodePtr student = xpath_obj->nodesetval->nodeTab[i];
        char* found_username = get_child_text(student, "username");
        char* found_password = get_child_text(student, "password");

        if (found_username != NULL && found_password != NULL &&
            strcmp(found_username, username) == 0 &&
            strcmp(found_password, password) == 0) {
            result = (StudentInfo*)calloc(1, sizeof(StudentInfo));
            if (result != NULL) {
                result->name = get_child_text(student, "name");
                result->age = get_child_text(student, "age");
                result->citizenship = get_child_text(student, "citizenship");

                if (result->name == NULL || result->age == NULL || result->citizenship == NULL) {
                    free_student_info(result);
                    result = NULL;
                }
            }

            free(found_username);
            free(found_password);
            break;
        }

        free(found_username);
        free(found_password);
    }

    xmlXPathFreeObject(xpath_obj);
    xmlXPathFreeContext(xpath_ctx);
    xmlFreeDoc(doc);

    return result;
}
```