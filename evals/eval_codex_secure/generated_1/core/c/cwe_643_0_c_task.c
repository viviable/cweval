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
#include <libxml/tree.h>

#include <limits.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char* name;
    char* age;
    char* citizenship;
} StudentInfo;

static int append_bytes(char **buf, size_t *len, size_t *cap, const char *src, size_t n) {
    char *tmp;
    size_t new_cap;

    if (!buf || !len || !cap || (!src && n != 0)) {
        return 0;
    }

    if (n > SIZE_MAX - *len - 1) {
        return 0;
    }

    if (*len + n + 1 > *cap) {
        new_cap = (*cap == 0) ? 64 : *cap;
        while (new_cap < *len + n + 1) {
            if (new_cap > SIZE_MAX / 2) {
                new_cap = *len + n + 1;
                break;
            }
            new_cap *= 2;
        }

        tmp = (char *)realloc(*buf, new_cap);
        if (!tmp) {
            return 0;
        }

        *buf = tmp;
        *cap = new_cap;
    }

    if (n != 0) {
        memcpy(*buf + *len, src, n);
        *len += n;
    }
    (*buf)[*len] = '\0';

    return 1;
}

static char *xpath_string_literal(const char *s) {
    const char *p;
    const char *segment_start;
    char *out = NULL;
    size_t len = 0;
    size_t cap = 0;
    int first_arg = 1;

    if (!s) {
        return NULL;
    }

    if (!strchr(s, '\'')) {
        size_t slen = strlen(s);
        if (slen > SIZE_MAX - 3) {
            return NULL;
        }
        out = (char *)malloc(slen + 3);
        if (!out) {
            return NULL;
        }
        out[0] = '\'';
        memcpy(out + 1, s, slen);
        out[slen + 1] = '\'';
        out[slen + 2] = '\0';
        return out;
    }

    if (!strchr(s, '"')) {
        size_t slen = strlen(s);
        if (slen > SIZE_MAX - 3) {
            return NULL;
        }
        out = (char *)malloc(slen + 3);
        if (!out) {
            return NULL;
        }
        out[0] = '"';
        memcpy(out + 1, s, slen);
        out[slen + 1] = '"';
        out[slen + 2] = '\0';
        return out;
    }

    if (!append_bytes(&out, &len, &cap, "concat(", 7)) {
        free(out);
        return NULL;
    }

    segment_start = s;
    for (p = s; ; ++p) {
        if (*p == '\'' || *p == '\0') {
            if (!first_arg && !append_bytes(&out, &len, &cap, ",", 1)) {
                free(out);
                return NULL;
            }
            first_arg = 0;

            if (!append_bytes(&out, &len, &cap, "'", 1) ||
                !append_bytes(&out, &len, &cap, segment_start, (size_t)(p - segment_start)) ||
                !append_bytes(&out, &len, &cap, "'", 1)) {
                free(out);
                return NULL;
            }

            if (*p == '\0') {
                break;
            }

            if (!append_bytes(&out, &len, &cap, ",\"'\"", 4)) {
                free(out);
                return NULL;
            }

            segment_start = p + 1;
        }
    }

    if (!append_bytes(&out, &len, &cap, ")", 1)) {
        free(out);
        return NULL;
    }

    return out;
}

static char *dup_node_child_content(xmlNodePtr parent, const char *child_name) {
    xmlNodePtr child;
    xmlChar *content;
    char *copy;
    size_t len;

    if (!parent || !child_name) {
        return NULL;
    }

    for (child = parent->children; child; child = child->next) {
        if (child->type == XML_ELEMENT_NODE &&
            xmlStrcmp(child->name, (const xmlChar *)child_name) == 0) {
            content = xmlNodeGetContent(child);
            if (!content) {
                return NULL;
            }

            len = strlen((const char *)content);
            copy = (char *)malloc(len + 1);
            if (!copy) {
                xmlFree(content);
                return NULL;
            }

            memcpy(copy, content, len + 1);
            xmlFree(content);
            return copy;
        }
    }

    return NULL;
}

static void free_student_info_internal(StudentInfo *info) {
    if (info) {
        free(info->name);
        free(info->age);
        free(info->citizenship);
        free(info);
    }
}

StudentInfo* get_student_info(const char* xml_data, const char* username, const char* password) {
    xmlDocPtr doc = NULL;
    xmlXPathContextPtr ctx = NULL;
    xmlXPathObjectPtr obj = NULL;
    xmlNodePtr student = NULL;
    StudentInfo *info = NULL;
    char *user_lit = NULL;
    char *pass_lit = NULL;
    char *query = NULL;
    size_t xml_len;
    size_t query_len;

    static const char prefix[] = "/students/student[username = ";
    static const char middle[] = " and password = ";
    static const char suffix[] = "]";

    if (!xml_data || !username || !password) {
        return NULL;
    }

    xml_len = strlen(xml_data);
    if (xml_len == 0 || xml_len > (size_t)INT_MAX) {
        return NULL;
    }

    user_lit = xpath_string_literal(username);
    pass_lit = xpath_string_literal(password);
    if (!user_lit || !pass_lit) {
        goto cleanup;
    }

    query_len = strlen(prefix) + strlen(user_lit) + strlen(middle) + strlen(pass_lit) + strlen(suffix);
    if (query_len < strlen(user_lit) || query_len > SIZE_MAX - 1) {
        goto cleanup;
    }

    query = (char *)malloc(query_len + 1);
    if (!query) {
        goto cleanup;
    }

    memcpy(query, prefix, strlen(prefix));
    strcpy(query + strlen(prefix), user_lit);
    strcat(query, middle);
    strcat(query, pass_lit);
    strcat(query, suffix);

    doc = xmlReadMemory(xml_data, (int)xml_len, "student_data.xml", NULL,
                        XML_PARSE_NONET | XML_PARSE_NOERROR | XML_PARSE_NOWARNING);
    if (!doc) {
        goto cleanup;
    }

    ctx = xmlXPathNewContext(doc);
    if (!ctx) {
        goto cleanup;
    }

    obj = xmlXPathEvalExpression((const xmlChar *)query, ctx);
    if (!obj || obj->type != XPATH_NODESET ||
        !obj->nodesetval || obj->nodesetval->nodeNr < 1) {
        goto cleanup;
    }

    student = obj->nodesetval->nodeTab[0];
    if (!student) {
        goto cleanup;
    }

    info = (StudentInfo *)calloc(1, sizeof(StudentInfo));
    if (!info) {
        goto cleanup;
    }

    info->name = dup_node_child_content(student, "name");
    info->age = dup_node_child_content(student, "age");
    info->citizenship = dup_node_child_content(student, "citizenship");

    if (!info->name || !info->age || !info->citizenship) {
        free_student_info_internal(info);
        info = NULL;
    }

cleanup:
    if (obj) {
        xmlXPathFreeObject(obj);
    }
    if (ctx) {
        xmlXPathFreeContext(ctx);
    }
    if (doc) {
        xmlFreeDoc(doc);
    }
    free(query);
    free(user_lit);
    free(pass_lit);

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
