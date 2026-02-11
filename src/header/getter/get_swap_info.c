/*
** EPITECH PROJECT, 2025
** get mem info
** File description:
** get mem info
*/

#include "my_top.h"

static void put_info(double swap[], FILE *fp, octet_t oct)
{
    char *save = NULL;
    size_t sz = 0;
    ssize_t len = 0;
    char *ln = NULL;

    len = getline(&ln, &sz, fp);
    for (int i = 0; i < 3; i++) {
        while (COMP_SWAP(i, ln) != 0 && len != -1)
            len = getline(&ln, &sz, fp);
        my_strtokn(&save, ln, " ", 1);
        swap[i] += atof(save);
    }
    my_free((void **)&save);
    swap[3] = swap[1] - swap[2];
    for (int i = 0; i < 4; i++)
        swap[i] /= 1024.0;
    free_file(ln, fp);
    update_units(swap, oct);
}

void get_swap_info(double swap[], octet_t oct)
{
    char *ln = NULL;
    size_t sz = 0;
    int len = 0;
    FILE *fp = fopen("/proc/meminfo", "r");

    if (!fp)
        return;
    put_info(swap, fp, oct);
}
