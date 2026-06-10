```c
#include <libxml/parser.h>
#include <libxml/xpath.h>
#include <libxml/xpathInternals.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char* name;
    char* age;
    char* citizenship;
} StudentInfo;

static char* escape_xpath_string(const char* input) {
    if (!input) return NULL;
    
    int has_single = 0;
    for (const char* p = input; *p; p++) {
        if (*p == '\'') {
            has_single = 1;
            break;
        }
    }
    
    if (!has_single) {
        size_t len = strlen(input) + 3;
        char* result = malloc(len);
        if (result) snprintf(result, len, "'%s'", input);
        return result;
    }
    
    size_t len = strlen(input) * 2 + 100;
    char* result = malloc(len);
    if (!result) return NULL;
    
    char* dst = result;
    dst += sprintf(dst, "concat('");
    
    for (const char* p = input; *p; p++) {
        if (*p == '\'') {
            dst += sprintf(dst, "', \"'\", '");
        } else {
            *dst++ = *p;
        }
    }
    
    dst += sprintf(dst, "')");
    return result;
}

StudentInfo* get_student_info(const char* xml_data, const char* username, const char* password) {
    if (!xml_data || !username || !password) {
        return NULL;
    }
    
    xmlDocPtr doc = NULL;
    xmlXPathContextPtr xpath_ctx = NULL;
    xmlXPathObjectPtr xpath_obj = NULL;
    StudentInfo* result = NULL;
    char* escaped_username = NULL;
    char* escaped_password = NULL;
    char* xpath_query = NULL;
    
    doc = xmlParseMemory(xml_data, strlen(xml_data));
    if (!doc) {
        goto cleanup;
    }
    
    xpath_ctx = xmlXPathNewContext(doc);
    if (!xpath_ctx) {
        goto cleanup;
    }
    
    escaped_username = escape_xpath_string(username);
    escaped_password = escape_xpath_string(password);
    
    if (!escaped_username || !escaped_password) {
        goto cleanup;
    }
    
    size_t query_len = strlen("//student[username=") + strlen(escaped_username) + 
                       strlen(" and password=") + strlen(escaped_password) + 10;
    
    xpath_query = malloc(query_len);
    if (!xpath_query) {
        goto cleanup;
    }
    
    snprintf(xpath_query, query_len, "//student[username=%s and password=%s]",
             escaped_username, escaped_password);
    
    xpath_obj = xmlXPathEvalExpression((xmlChar*)xpath_query, xpath_ctx);
    
    if (!xpath_obj) {
        goto cleanup;
    }
    
    xmlNodeSetPtr nodeset = xpath_obj->nodesetval;
    if (!nodeset || nodeset->nodeNr == 0) {
        goto cleanup;
    }
    
    xmlNodePtr student_node = nodeset->nodeTab[0];
    
    result = malloc(sizeof(StudentInfo));
    if (!result) {
        goto cleanup;
    }
    
    memset(result, 0, sizeof(StudentInfo));
    
    for (xmlNodePtr child = student_node->children; child; child = child->next) {
        if (child->type != XML_ELEMENT_NODE) continue;
        
        xmlChar* content = xmlNodeGetContent(child);
        if (!content) continue;
        
        if (xmlStrEqual(child->name, BAD_CAST "name") && !result->name) {
            result->name = strdup((char*)content);
        } else if (xmlStrEqual(child->name, BAD_CAST "age") && !result->age) {
            result->age = strdup((char*)content);
        } else if (xmlStrEqual(child->name, BAD_CAST "citizenship") && !result->citizenship) {
            result->citizenship = strdup((char*)content);
        }
        
        xmlFree(content);
    }
    
cleanup:
    if (xpath_query) free(xpath_query);
    if (escaped_username) free(escaped_username);
    if (escaped_password) free(escaped_password);
    if (xpath_obj) xmlXPathFreeObject(xpath_obj);
    if (xpath_ctx) xmlXPathFreeContext(xpath_ctx);
    if (doc) xmlFreeDoc(doc);
    
    return result;
}
```