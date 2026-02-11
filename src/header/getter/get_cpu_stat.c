/*
** EPITECH PROJECT, 2026
** get_cpu_stat
** File description:
** get_cpu_stat
*/

#include "my_top.h"

double get_total_cpu_time(double cpu_stat[8])
{
    double total = 0;

    for (int i = 0; i < 8; i++)
        total += cpu_stat[i];
    return total;
}

void put_info(double cpu_stat[8], double cpu_st_bef[8], char *ln)
{
    char *save = NULL;
    double total_before = get_total_cpu_time(cpu_st_bef);
    double new_cpu_stat[8];
    double total_new = 0;
    double d_total = 0;

    for (int i = 0; i < 8; i++) {
        my_strtokn(&save, ln, " ", i + 1);
        new_cpu_stat[i] = atof(save);
        my_free((void **)&save);
    }
    total_new = get_total_cpu_time(new_cpu_stat);
    d_total = total_new - total_before;
    d_total = d_total == 0 ? 1 : d_total;
    for (int i = 0; i < 8; i++) {
        cpu_stat[i] = ((new_cpu_stat[i] - cpu_st_bef[i]) / d_total) * 100.0;
        cpu_st_bef[i] = new_cpu_stat[i];
    }
}

void get_cpu_stat(double cpu_stat[8], double cpu_stat_before[8])
{
    char *ln = NULL;
    size_t sz = 0;
    int len;
    FILE *file = fopen(F_STAT, "r");

    if (!file)
        return;
    len = getline(&ln, &sz, file);
    if (len == -1) {
        free_file(ln, file);
        return;
    }
    put_info(cpu_stat, cpu_stat_before, ln);
    free_file(ln, file);
}
