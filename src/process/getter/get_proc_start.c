/*
** EPITECH PROJECT, 2025
** get proc start
** File description:
** get proc start
*/

#include "my_top.h"

char *get_proc_start(char *str_utime, char *str_stime)
{
    long utime = atol(str_utime);
    long stime = atol(str_stime);
    double time = (double)(utime + stime) / CLK_TCK;
    char *result = NULL;

    asprintf(&result, "%d:%05.2lf", (int)(time / 60), fmod(time, 60.0));
    if (!result)
        return NULL;
    free(str_stime);
    free(str_utime);
    return result;
}
