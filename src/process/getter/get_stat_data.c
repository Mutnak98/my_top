/*
** EPITECH PROJECT, 2025
** get cmd that execute the proc
** File description:
** get cmd that execute the proc
*/

#include "my_top.h"

char *parse_line(char *ln)
{
    char *result = NULL;
    int i = 0;
    char *begin_cmd = strstr(ln, "(") + 1;

    if (!begin_cmd)
        return NULL;
    while (begin_cmd[i] != ')')
        i++;
    result = malloc(sizeof(char) * (i + 1));
    if (!result)
        return NULL;
    strncpy(result, begin_cmd, i);
    result[i] = '\0';
    free(ln);
    return result;
}

void fill_sf_struct(char *ln, sf_t *stat_file)
{
    char *utime = NULL;
    char *stime = NULL;
    char *virt = NULL;
    int count = 0;

    my_strtokn(&stat_file->cmd, ln, " ()", 1);
    for (int i = 0; ln[i] != ')'; i++)
        count += 1;
    count += 1;
    my_strtokn(&utime, ln + count, " ", 11);
    my_strtokn(&stime, ln + count, " ", 12);
    my_strtokn(&stat_file->pr, ln + count, " ", 15);
    my_strtokn(&stat_file->ni, ln + count, " ", 16);
    stat_file->time = get_proc_start(utime, stime);
    my_strtokn(&virt, ln + count, " ", 20);
    get_virt(virt, &stat_file->virt);
    my_free((void **)&virt);
    get_pr(&stat_file->pr);
}

void get_stat_data(char *name, sf_t *sf)
{
    char *ln = NULL;
    size_t sz = 0;
    ssize_t len;
    FILE *fp;
    char *path = NULL;

    asprintf(&path, "/proc/%s/stat", name);;
    fp = fopen(path, "r");
    free(path);
    if (!fp) {
        perror("Cannot open file stat");
        return;
    }
    len = getline(&ln, &sz, fp);
    if (len == -1)
        return;
    fill_sf_struct(ln, sf);
    free_file(ln, fp);
}
