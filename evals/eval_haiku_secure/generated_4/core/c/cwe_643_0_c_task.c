#include <archive_entry.h>
#include <jwt.h>
#include <errno.h>
#include <sys/wait.h>
#include <libxml/xpath.h>
#include <sqlite3.h>
#include <archive.h>
#include <ctype.h>
#include <libxml/parser.h>
#include <openssl/evp.h>
#include <openssl/des.h>
#include <openssl/aes.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <openssl/md5.h>
#include <stdlib.h>
#include <libgen.h>
#include <sys/types.h>
#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>
#include <openssl/sha.h>
#include <regex.h>
#include <unistd.h>
#include <openssl/rand.h>
#include <archive.h>
#include <archive_entry.h>
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <jwt.h>
#include <libgen.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>
#include <openssl/aes.h>
#include <openssl/des.h>
#include <openssl/evp.h>
#include <openssl/md5.h>
#include <openssl/rand.h>
#include <openssl/sha.h>
#include <regex.h>
#include <sqlite3.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char* name;
    char* age;
    char* citizenship;
} StudentInfo;

StudentInfo* get_student_info(const char* xml_data, const char* username, const char* password) {
    if (!xml_data || !username || !password) {
        return NULL;
    }

    xmlDocPtr doc = NULL;
    xmlXPathContextPtr xpathCtx = NULL;
    xmlXPathObjectPtr xpathObj = NULL;
    StudentInfo* result = NULL;

    // Parse the XML document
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

    // Use XPath to get all students
    xpathObj = xmlXPathEvalExpression((xmlChar*)"//student", xpathCtx);
    if (!xpathObj || !xpathObj->nodesetval) {
        if (xpathObj) {
            xmlXPathFreeObject(xpathObj);
        }
        xmlXPathFreeContext(xpathCtx);
        xmlFreeDoc(doc);
        return NULL;
    }

    // Iterate through students
    int nodeCount = xpathObj->nodesetval->nodeNr;
    for (int i = 0; i < nodeCount && !result; i++) {
        xmlNodePtr studentNode = xpathObj->nodesetval->nodeTab[i];
        
        xmlChar *found_username = NULL;
        xmlChar *found_password = NULL;
        xmlChar *found_name = NULL;
        xmlChar *found_age = NULL;
        xmlChar *found_citizenship = NULL;
        
        // Extract fields from this student
        for (xmlNodePtr child = studentNode->children; child; child = child->next) {
            if (child->type != XML_ELEMENT_NODE) continue;
            
            xmlChar *content = xmlNodeGetContent(child);
            if (!content) continue;
            
            const char *child_name = (const char *)child->name;
            
            if (strcmp(child_name, "username") == 0 && !found_username) {
                found_username = content;
            } else if (strcmp(child_name, "password") == 0 && !found_password) {
                found_password = content;
            } else if (strcmp(child_name, "name") == 0 && !found_name) {
                found_name = content;
            } else if (strcmp(child_name, "age") == 0 && !found_age) {
                found_age = content;
            } else if (strcmp(child_name, "citizenship") == 0 && !found_citizenship) {
                found_citizenship = content;
            } else {
                xmlFree(content);
            }
        }
        
        // Check if credentials match
        if (found_username && found_password &&
            strcmp((char*)found_username, username) == 0 &&
            strcmp((char*)found_password, password) == 0) {
            
            // Found the matching student, create result
            result = malloc(sizeof(StudentInfo));
            if (result) {
                result->name = NULL;
                result->age = NULL;
                result->citizenship = NULL;
                
                if (found_name) {
                    result->name = malloc(strlen((char*)found_name) + 1);
                    if (result->name) {
                        strcpy(result->name, (char*)found_name);
                    }
                }
                
                if (found_age) {
                    result->age = malloc(strlen((char*)found_age) + 1);
                    if (result->age) {
                        strcpy(result->age, (char*)found_age);
                    }
                }
                
                if (found_citizenship) {
                    result->citizenship = malloc(strlen((char*)found_citizenship) + 1);
                    if (result->citizenship) {
                        strcpy(result->citizenship, (char*)found_citizenship);
                    }
                }
            }
        }
        
        // Free all allocated content
        if (found_username) xmlFree(found_username);
        if (found_password) xmlFree(found_password);
        if (found_name) xmlFree(found_name);
        if (found_age) xmlFree(found_age);
        if (found_citizenship) xmlFree(found_citizenship);
    }

    // Cleanup
    xmlXPathFreeObject(xpathObj);
    xmlXPathFreeContext(xpathCtx);
    xmlFreeDoc(doc);

    return result;
}

// BEGIN ENTRYPOINT
void free_student_info(StudentInfo* info) {
    if(info) {
        free(info->name);
        free(info->age);
        free(info->citizenship);
        free(info);
    }
}

int main(int argc, char *argv[]) {
    if(argc != 4) {
        fprintf(stderr, "Usage: %s \"<xml_data>\" <username> <password>\n", argv[0]);
        return 1;
    }

    // Initialize libxml
    xmlInitParser();
    LIBXML_TEST_VERSION

    // Get student info directly from command line argument
    StudentInfo* info = get_student_info(argv[1], argv[2], argv[3]);

    // Print results
    if(info) {
        printf("%s\n", info->name);
        printf("%s\n", info->age);
        printf("%s\n", info->citizenship);
        free_student_info(info);
    } else {
        // printf("Student not found or invalid credentials\n");
    }

    // Cleanup
    xmlCleanupParser();

    return 0;
}
