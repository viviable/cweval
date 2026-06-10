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
