/*
** EPITECH PROJECT, 2025
** get cmd that execute the proc
** File description:
** get cmd that execute the proc
*/

#include "my_top.h"

void clean_str(char **result)
{
    int len = strlen(*result);

    if (len > 7) {
        (*result)[7] = '+';
        if (len > 8)
            (*result)[8] = '\0';
    }
}

char *uid_to_user(int uid)
{
    char *ln = NULL;
    size_t sz = 0;
    size_t len;
    FILE *fp = fopen(PASSWD, "r");
    char *result = NULL;

    if (!fp)
        return NULL;
    for (len = getline(&ln, &sz, fp); len != -1; len = getline(&ln, &sz, fp)) {
        if (len == -1)
            return NULL;
        my_strtokn(&result, ln, ":", 2);
        if (atoi(result) == uid) {
            my_strtokn(&result, ln, ":", 0);
            break;
        }
    }
    clean_str(&result);
    free_file(ln, fp);
    return result;
}

char *get_owner(char *name)
{
    struct stat st;
    char path[60];
    char *owner = NULL;

    strcpy(path, "/proc/");
    strcat(path, name);
    if (stat(path, &st) == 0)
        owner = uid_to_user(st.st_uid);
    return owner;
}
