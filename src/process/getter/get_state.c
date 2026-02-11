/*
** EPITECH PROJECT, 2025
** get cmd that execute the proc
** File description:
** get cmd that execute the proc
*/

#include "my_top.h"

void get_state(char *name, sf_t *stat_file)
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
        perror("Cannot open file status");
        return;
    }
    for (len = getline(&ln, &sz, fp); len != -1; len = getline(&ln, &sz, fp)) {
        if (strncmp(ln, "State", 5) != 0)
            continue;
        stat_file->state = ln[7];
        break;
    }
    free_file(ln, fp);
}
