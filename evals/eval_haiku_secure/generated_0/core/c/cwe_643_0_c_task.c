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
    StudentInfo* student_info = NULL;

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

    // Register variables for username and password to safely pass them to XPath
    xmlXPathRegisterVariable(xpathCtx, (const xmlChar*)"username",
        xmlXPathNewString((const xmlChar*)username));
    xmlXPathRegisterVariable(xpathCtx, (const xmlChar*)"password",
        xmlXPathNewString((const xmlChar*)password));

    // Use XPath query with variables to find the student
    xpathObj = xmlXPathEvalExpression(
        (const xmlChar*)"//student[username=$username and password=$password]",
        xpathCtx);
    
    if (!xpathObj) {
        xmlXPathFreeContext(xpathCtx);
        xmlFreeDoc(doc);
        return NULL;
    }

    xmlNodeSetPtr nodeset = xpathObj->nodesetval;
    if (nodeset && nodeset->nodeNr > 0) {
        xmlNodePtr student_node = nodeset->nodeTab[0];

        // Allocate StudentInfo structure
        student_info = (StudentInfo*)malloc(sizeof(StudentInfo));
        if (student_info) {
            student_info->name = NULL;
            student_info->age = NULL;
            student_info->citizenship = NULL;

            // Extract name, age, and citizenship from the student node
            for (xmlNodePtr child = student_node->children; child; child = child->next) {
                if (child->type != XML_ELEMENT_NODE) {
                    continue;
                }

                xmlChar* content = xmlNodeGetContent(child);
                if (!content) {
                    continue;
                }

                if (xmlStrEqual(child->name, (const xmlChar*)"name")) {
                    student_info->name = (char*)xmlStrdup(content);
                } else if (xmlStrEqual(child->name, (const xmlChar*)"age")) {
                    student_info->age = (char*)xmlStrdup(content);
                } else if (xmlStrEqual(child->name, (const xmlChar*)"citizenship")) {
                    student_info->citizenship = (char*)xmlStrdup(content);
                }

                xmlFree(content);
            }
        }
    }

    // Clean up
    xmlXPathFreeObject(xpathObj);
    xmlXPathFreeContext(xpathCtx);
    xmlFreeDoc(doc);

    return student_info;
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
