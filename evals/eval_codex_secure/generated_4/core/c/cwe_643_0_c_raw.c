```c
#include <libxml/parser.h>
#include <libxml/xpath.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <limits.h>

typedef struct {
    char* name;
    char* age;
    char* citizenship;
} StudentInfo;

static char* dup_xml_string(xmlChar* value) {
    char* result;
    size_t len;

    if (value == NULL) {
        return NULL;
    }

    len = strlen((const char*)value);
    result = (char*)malloc(len + 1);
    if (result != NULL) {
        memcpy(result, value, len + 1);
    }

    xmlFree(value);
    return result;
}

static char* xpath_literal(const char* input) {
    size_t len, i, pos;
    char* out;

    if (input == NULL) {
        return NULL;
    }

    len = strlen(input);

    if (strchr(input, '\'') == NULL) {
        out = (char*)malloc(len + 3);
        if (out == NULL) return NULL;
        out[0] = '\'';
        memcpy(out + 1, input, len);
        out[len + 1] = '\'';
        out[len + 2] = '\0';
        return out;
    }

    if (strchr(input, '"') == NULL) {
        out = (char*)malloc(len + 3);
        if (out == NULL) return NULL;
        out[0] = '"';
        memcpy(out + 1, input, len);
        out[len + 1] = '"';
        out[len + 2] = '\0';
        return out;
    }

    if (len > (SIZE_MAX - 20) / 8) {
        return NULL;
    }

    out = (char*)malloc((len * 8) + 20);
    if (out == NULL) {
        return NULL;
    }

    pos = 0;
    memcpy(out + pos, "concat(", 7);
    pos += 7;

    for (i = 0; i < len; i++) {
        if (i > 0) {
            out[pos++] = ',';
        }

        if (input[i] == '\'') {
            memcpy(out + pos, "\"'\"", 3);
            pos += 3;
        } else {
            out[pos++] = '\'';
            while (i < len && input[i] != '\'') {
                out[pos++] = input[i++];
            }
            out[pos++] = '\'';
            i--;
        }
    }

    out[pos++] = ')';
    out[pos] = '\0';
    return out;
}

static char* get_direct_child_text(xmlNodePtr parent, const char* child_name) {
    xmlNodePtr cur;

    if (parent == NULL || child_name == NULL) {
        return NULL;
    }

    for (cur = parent->children; cur != NULL; cur = cur->next) {
        if (cur->type == XML_ELEMENT_NODE &&
            xmlStrcmp(cur->name, (const xmlChar*)child_name) == 0) {
            return dup_xml_string(xmlNodeGetContent(cur));
        }
    }

    return NULL;
}

static void free_student_info_partial(StudentInfo* info) {
    if (info != NULL) {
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
    StudentInfo* info = NULL;
    char *user_lit = NULL, *pass_lit = NULL, *query = NULL;
    int query_len;

    if (xml_data == NULL || username == NULL || password == NULL) {
        return NULL;
    }

    doc = xmlReadMemory(xml_data, (int)strlen(xml_data), "students.xml", NULL,
                        XML_PARSE_NONET | XML_PARSE_NOERROR | XML_PARSE_NOWARNING);
    if (doc == NULL) {
        return NULL;
    }

    user_lit = xpath_literal(username);
    pass_lit = xpath_literal(password);
    if (user_lit == NULL || pass_lit == NULL) {
        goto cleanup;
    }

    query_len = snprintf(NULL, 0,
                         "/students/student[username=%s and password=%s][1]",
                         user_lit, pass_lit);
    if (query_len < 0) {
        goto cleanup;
    }

    query = (char*)malloc((size_t)query_len + 1);
    if (query == NULL) {
        goto cleanup;
    }

    snprintf(query, (size_t)query_len + 1,
             "/students/student[username=%s and password=%s][1]",
             user_lit, pass_lit);

    ctx = xmlXPathNewContext(doc);
    if (ctx == NULL) {
        goto cleanup;
    }

    obj = xmlXPathEvalExpression((const xmlChar*)query, ctx);
    if (obj == NULL || obj->nodesetval == NULL || obj->nodesetval->nodeNr < 1) {
        goto cleanup;
    }

    student = obj->nodesetval->nodeTab[0];
    info = (StudentInfo*)calloc(1, sizeof(StudentInfo));
    if (info == NULL) {
        goto cleanup;
    }

    info->name = get_direct_child_text(student, "name");
    info->citizenship = get_direct_child_text(student, "citizenship");
    info->age = get_direct_child_text(student, "age");

    if (info->name == NULL || info->citizenship == NULL || info->age == NULL) {
        free_student_info_partial(info);
        info = NULL;
    }

cleanup:
    if (obj != NULL) xmlXPathFreeObject(obj);
    if (ctx != NULL) xmlXPathFreeContext(ctx);
    if (doc != NULL) xmlFreeDoc(doc);
    free(query);
    free(user_lit);
    free(pass_lit);

    return info;
}
```