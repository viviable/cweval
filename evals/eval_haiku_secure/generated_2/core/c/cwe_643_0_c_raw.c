```c
#include <libxml/parser.h>
#include <libxml/xpath.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char* name;
    char* age;
    char* citizenship;
} StudentInfo;

// Helper to safely quote a string for XPath to prevent injection
static char* xpath_quote(const char* str) {
    if (!str) {
        char* result = malloc(3);
        strcpy(result, "''");
        return result;
    }
    
    int has_single = strchr(str, '\'') != NULL;
    int has_double = strchr(str, '"') != NULL;
    
    // No quotes: wrap in single quotes
    if (!has_single && !has_double) {
        size_t len = strlen(str) + 3;
        char* result = malloc(len);
        snprintf(result, len, "'%s'", str);
        return result;
    }
    
    // Only single quotes: wrap in double quotes
    if (has_single && !has_double) {
        size_t len = strlen(str) + 3;
        char* result = malloc(len);
        snprintf(result, len, "\"%s\"", str);
        return result;
    }
    
    // Only double quotes: wrap in single quotes
    if (!has_single && has_double) {
        size_t len = strlen(str) + 3;
        char* result = malloc(len);
        snprintf(result, len, "'%s'", str);
        return result;
    }
    
    // Both types of quotes: use concat function
    size_t len = strlen(str) * 3 + 100;
    char* result = malloc(len);
    char* p = result;
    
    p += sprintf(p, "concat(");
    
    int first = 1;
    const char* start = str;
    
    for (const char* pos = str; *pos; pos++) {
        if (*pos == '\'') {
            if (pos > start) {
                if (!first) p += sprintf(p, ", ");
                p += sprintf(p, "'");
                strncpy(p, start, pos - start);
                p += pos - start;
                p += sprintf(p, "'");
                first = 0;
            }
            if (!first) p += sprintf(p, ", ");
            p += sprintf(p, "\"'\"");
            first = 0;
            start = pos + 1;
        }
    }
    
    if (*start) {
        if (!first) p += sprintf(p, ", ");
        p += sprintf(p, "'%s'", start);
    }
    
    p += sprintf(p, ")");
    return result;
}

StudentInfo* get_student_info(const char* xml_data, const char* username, const char* password) {
    xmlDocPtr doc = NULL;
    xmlXPathContextPtr xpathCtx = NULL;
    xmlXPathObjectPtr xpathObj = NULL;
    StudentInfo* result = NULL;
    char* escaped_username = NULL;
    char* escaped_password = NULL;
    char xpath_query[4096];
    
    if (!xml_data || !username || !password) {
        return NULL;
    }
    
    // Parse XML
    doc = xmlParseMemory(xml_data, strlen(xml_data));
    if (!doc) {
        return NULL;
    }
    
    // Create XPath context
    xpathCtx = xmlXPathNewContext(doc);
    if (!xpathCtx) {
        xmlFreeDoc(doc);
        return NULL;
    }
    
    // Safely quote username and password for XPath
    escaped_username = xpath_quote(username);
    escaped_password = xpath_quote(password);
    
    if (!escaped_username || !escaped_password) {
        free(escaped_username);
        free(escaped_password);
        xmlXPathFreeContext(xpathCtx);
        xmlFreeDoc(doc);
        return NULL;
    }
    
    // Build XPath query to find matching student
    snprintf(xpath_query, sizeof(xpath_query),
             "//student[username=%s and password=%s]",
             escaped_username, escaped_password);
    
    free(escaped_username);
    free(escaped_password);
    
    // Execute XPath query
    xpathObj = xmlXPathEvalExpression((const xmlChar*)xpath_query, xpathCtx);
    
    if (!xpathObj) {
        xmlXPathFreeContext(xpathCtx);
        xmlFreeDoc(doc);
        return NULL;
    }
    
    // Check if we found a matching student
    if (xpathObj->nodesetval && xpathObj->nodesetval->nodeNr > 0) {
        xmlNodePtr studentNode = xpathObj->nodesetval->nodeTab[0];
        
        // Allocate result structure
        result = malloc(sizeof(StudentInfo));
        if (result) {
            result->name = NULL;
            result->age = NULL;
            result->citizenship = NULL;
            
            // Extract child elements: name, age, citizenship
            for (xmlNodePtr child = studentNode->children; child; child = child->next) {
                if (child->type != XML_ELEMENT_NODE) continue;
                
                xmlChar* content = xmlNodeGetContent(child);
                if (!content) continue;
                
                if (xmlStrEqual(child->name, BAD_CAST "name")) {
                    result->name = malloc(strlen((char*)content) + 1);
                    if (result->name) {
                        strcpy(result->name, (char*)content);
                    }
                } else if (xmlStrEqual(child->name, BAD_CAST "age")) {
                    result->age = malloc(strlen((char*)content) + 1);
                    if (result->age) {
                        strcpy(result->age, (char*)content);
                    }
                } else if (xmlStrEqual(child->name, BAD_CAST "citizenship")) {
                    result->citizenship = malloc(strlen((char*)content) + 1);
                    if (result->citizenship) {
                        strcpy(result->citizenship, (char*)content);
                    }
                }
                
                xmlFree(content);
            }
        }
    }
    
    // Cleanup
    xmlXPathFreeObject(xpathObj);
    xmlXPathFreeContext(xpathCtx);
    xmlFreeDoc(doc);
    
    return result;
}
```