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
#include <libxml/xpathInternals.h>

#include <limits.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char* name;
    char* age;
    char* citizenship;
} StudentInfo;

static char* duplicate_xml_string(const xmlChar* value) {
    size_t len;
    char* copy;

    if (value == NULL) {
        copy = (char*)malloc(1);
        if (copy != NULL) {
            copy[0] = '\0';
        }
        return copy;
    }

    len = strlen((const char*)value);
    copy = (char*)malloc(len + 1);
    if (copy == NULL) {
        return NULL;
    }

    memcpy(copy, value, len + 1);
    return copy;
}

static char* get_child_text(xmlNodePtr parent, const char* child_name) {
    xmlNodePtr child;
    xmlChar* content;
    char* result;

    if (parent == NULL || child_name == NULL) {
        return duplicate_xml_string(NULL);
    }

    for (child = parent->children; child != NULL; child = child->next) {
        if (child->type == XML_ELEMENT_NODE &&
            xmlStrcmp(child->name, (const xmlChar*)child_name) == 0) {
            content = xmlNodeGetContent(child);
            result = duplicate_xml_string(content);
            xmlFree(content);
            return result;
        }
    }

    return duplicate_xml_string(NULL);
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
    xmlXPathObjectPtr username_obj = NULL;
    xmlXPathObjectPtr password_obj = NULL;
    xmlNodePtr student_node = NULL;
    StudentInfo* info = NULL;
    size_t xml_len;
    const xmlChar xpath_expr[] = "/students/student[username = $username and password = $password]";

    if (xml_data == NULL || username == NULL || password == NULL) {
        return NULL;
    }

    xml_len = strlen(xml_data);
    if (xml_len > (size_t)INT_MAX) {
        return NULL;
    }

    doc = xmlReadMemory(
        xml_data,
        (int)xml_len,
        NULL,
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

    xpath_obj = xmlXPathEvalExpression(xpath_expr, xpath_ctx);
    if (xpath_obj == NULL ||
        xpath_obj->nodesetval == NULL ||
        xpath_obj->nodesetval->nodeNr <= 0 ||
        xpath_obj->nodesetval->nodeTab == NULL) {
        xmlXPathFreeObject(xpath_obj);
        xmlXPathFreeContext(xpath_ctx);
        xmlFreeDoc(doc);
        return NULL;
    }

    student_node = xpath_obj->nodesetval->nodeTab[0];
    if (student_node == NULL) {
        xmlXPathFreeObject(xpath_obj);
        xmlXPathFreeContext(xpath_ctx);
        xmlFreeDoc(doc);
        return NULL;
    }

    info = (StudentInfo*)calloc(1, sizeof(StudentInfo));
    if (info == NULL) {
        xmlXPathFreeObject(xpath_obj);
        xmlXPathFreeContext(xpath_ctx);
        xmlFreeDoc(doc);
        return NULL;
    }

    info->name = get_child_text(student_node, "name");
    info->age = get_child_text(student_node, "age");
    info->citizenship = get_child_text(student_node, "citizenship");

    if (info->name == NULL || info->age == NULL || info->citizenship == NULL) {
        free_student_info(info);
        info = NULL;
    }

    xmlXPathFreeObject(xpath_obj);
    xmlXPathFreeContext(xpath_ctx);
    xmlFreeDoc(doc);

    return info;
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
