/*
** EPITECH PROJECT, 2025
** get tasks
** File description:
** get tasks
*/

#include "my_top.h"

void increase_tasks(char *ln, int *tasks)
{
    if (strstr(ln, "running"))
        tasks[1]++;
    if (strstr(ln, "idle") || strstr(ln, "sleeping"))
        tasks[2]++;
    if (strstr(ln, "stopped"))
        tasks[3]++;
    if (strstr(ln, "zombie"))
        tasks[4]++;
}

void update_stats(char *name, int *tasks)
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
        if (strncmp(ln, "State:", 6) != 0)
            continue;
        increase_tasks(ln, tasks);
        break;
    }
    free_file(ln, fp);
}

void update_tasks(int *tasks, char *name)
{
    for (int i = 0; name[i] != '\0'; i++)
        if (name[i] < '0' || name[i] > '9')
            return;
    tasks[0]++;
    update_stats(name, tasks);
}

void get_tasks(int tasks[])
{
    struct dirent *pDirent = NULL;
    DIR *pDir = NULL;

    pDir = opendir("/proc");
    if (pDir == NULL)
        return;
    for (pDirent = readdir(pDir); pDirent != NULL; pDirent = readdir(pDir))
        update_tasks(tasks, pDirent->d_name);
    closedir(pDir);
}
