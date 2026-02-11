/*
** EPITECH PROJECT, 2025
** get load avg
** File description:
** get load avg
*/

#include "my_top.h"

bool get_load_avg(double loadavg[])
{
    char *ln = NULL;
    char *save = NULL;
    size_t sz = 0;
    int len;
    FILE *fp = fopen("/proc/loadavg", "r");

    if (!fp)
        return TRUE;
    len = getline(&ln, &sz, fp);
    if (len == -1) {
        free_file(ln, fp);
        return TRUE;
    }
    loadavg[0] = atof(strtok_r(ln, " /", &save));
    for (int i = 1; i < 6; i++)
        loadavg[i] = atof(strtok_r(NULL, " /", &save));
    free_file(ln, fp);
    return FALSE;
}
