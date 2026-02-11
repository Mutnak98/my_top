/*
** EPITECH PROJECT, 2025
** res and shr getter
** File description:
** res and shr getter
*/

#include "my_top.h"


void fill_res_shr(char *line, mem_val_t *res, mem_val_t *shr, double *res_save)
{
    char *value = NULL;
    int val_int;

    if (strncmp(line, "VmRSS", 4) == 0) {
        my_strtokn(&value, line, " ", 1);
        res->value = atoi(value);
        *res_save = res->value;
        free(value);
    }
    if (strncmp(line, "RssFile", 6) == 0) {
        my_strtokn(&value, line, " ", 1);
        shr->value = atoi(value);
        free(value);
    }
    fix_len(shr);
    fix_len(res);
}

void get_res_shr(char *name, mem_val_t *res, mem_val_t *shr, double *res_save)
{
    char *ln = NULL;
    size_t sz = 0;
    ssize_t len;
    FILE *fp;
    char *path = NULL;

    asprintf(&path, "/proc/%s/status", name);;
    fp = fopen(path, "r");
    free(path);
    if (!fp) {
        perror("Cannot open file stat");
        return;
    }
    len = getline(&ln, &sz, fp);
    for (; len != -1; len = getline(&ln, &sz, fp)) {
        if (len == -1)
            break;
        fill_res_shr(ln, res, shr, res_save);
    }
    free_file(ln, fp);
}
