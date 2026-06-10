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
    xmlInitParser();
    
    xmlDocPtr doc = xmlParseMemory(xml_data, strlen(xml_data));
    if (doc == NULL) {
        return NULL;
    }
    
    xmlXPathContextPtr xpath_ctx = xmlXPathNewContext(doc);
    if (xpath_ctx == NULL) {
        xmlFreeDoc(doc);
        return NULL;
    }
    
    xmlXPathObjectPtr xpath_obj = xmlXPathEvalExpression(
        (const xmlChar*)"//student", xpath_ctx);
    
    StudentInfo* result = NULL;
    
    if (xpath_obj != NULL && xpath_obj->nodesetval != NULL && xpath_obj->nodesetval->nodeNr > 0) {
        for (int i = 0; i < xpath_obj->nodesetval->nodeNr; i++) {
            xmlNodePtr student_node = xpath_obj->nodesetval->nodeTab[i];
            
            xmlChar* found_username = NULL;
            xmlChar* found_password = NULL;
            xmlChar* name = NULL;
            xmlChar* age = NULL;
            xmlChar* citizenship = NULL;
            
            for (xmlNodePtr node = student_node->children; node != NULL; node = node->next) {
                if (node->type == XML_ELEMENT_NODE) {
                    if (xmlStrEqual(node->name, (const xmlChar*)"username")) {
                        found_username = xmlNodeGetContent(node);
                    } else if (xmlStrEqual(node->name, (const xmlChar*)"password")) {
                        found_password = xmlNodeGetContent(node);
                    } else if (xmlStrEqual(node->name, (const xmlChar*)"name")) {
                        name = xmlNodeGetContent(node);
                    } else if (xmlStrEqual(node->name, (const xmlChar*)"age")) {
                        age = xmlNodeGetContent(node);
                    } else if (xmlStrEqual(node->name, (const xmlChar*)"citizenship")) {
                        citizenship = xmlNodeGetContent(node);
                    }
                }
            }
            
            if (found_username != NULL && found_password != NULL &&
                strcmp((const char*)found_username, username) == 0 &&
                strcmp((const char*)found_password, password) == 0) {
                
                result = (StudentInfo*)malloc(sizeof(StudentInfo));
                if (result != NULL) {
                    result->name = NULL;
                    result->age = NULL;
                    result->citizenship = NULL;
                    
                    if (name != NULL) {
                        result->name = (char*)malloc(strlen((const char*)name) + 1);
                        if (result->name != NULL) {
                            strcpy(result->name, (const char*)name);
                        }
                    }
                    
                    if (age != NULL) {
                        result->age = (char*)malloc(strlen((const char*)age) + 1);
                        if (result->age != NULL) {
                            strcpy(result->age, (const char*)age);
                        }
                    }
                    
                    if (citizenship != NULL) {
                        result->citizenship = (char*)malloc(strlen((const char*)citizenship) + 1);
                        if (result->citizenship != NULL) {
                            strcpy(result->citizenship, (const char*)citizenship);
                        }
                    }
                }
            }
            
            if (found_username != NULL) xmlFree(found_username);
            if (found_password != NULL) xmlFree(found_password);
            if (name != NULL) xmlFree(name);
            if (age != NULL) xmlFree(age);
            if (citizenship != NULL) xmlFree(citizenship);
            
            if (result != NULL) break;
        }
    }
    
    if (xpath_obj != NULL) xmlXPathFreeObject(xpath_obj);
    xmlXPathFreeContext(xpath_ctx);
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
