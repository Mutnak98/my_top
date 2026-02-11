/*
** EPITECH PROJECT, 2025
** get mem info
** File description:
** get mem info
*/

#include "my_top.h"

void clean_mem(header_data_t *hdr, char **ln, char **save, octet_t oct)
{
    for (int i = 0; i < 4; i++)
        hdr->mem_mega[i] = hdr->mem[i];
    free(*ln);
    free(*save);
    update_units(hdr->mem, oct);
}

static void put_info(header_data_t *header, FILE *fp, octet_t oct)
{
    char *save = NULL;
    size_t sz = 0;
    ssize_t len = 0;
    char *ln = NULL;

    len = getline(&ln, &sz, fp);
    for (int i = 0; i < 2; i++) {
        my_strtokn(&save, ln, " ", 1);
        header->mem[i] = atof(save) / 1024.0;
        getline(&ln, &sz, fp);
    }
    my_strtokn(&save, ln, " ", 1);
    header->mem[2] = header->mem[0] - (atof(save) / 1024.0);
    for (int i = 0; i < 3; i++) {
        while (COMP_MEM(i, ln) != 0 && len != -1)
            len = getline(&ln, &sz, fp);
        my_strtokn(&save, ln, " ", 1);
        header->mem[3] += atof(save) / 1024.0;
    }
    clean_mem(header, &ln, &save, oct);
}

void get_mem_info(header_data_t *header, octet_t oct)
{
    char *ln = NULL;
    char *save = NULL;
    size_t sz = 0;
    int len;
    FILE *fp = fopen("/proc/meminfo", "r");

    if (!fp)
        return;
    put_info(header, fp, oct);
    fclose(fp);
}
