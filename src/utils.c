/*
** EPITECH PROJECT, 2025
** utils
** File description:
** utils
*/

#include "my_top.h"

void move_down(global_t *global, int n)
{
    YLINE(global) += n;
    wmove(WINDOW(global), YLINE(global), 0);
}

void free_file(char *line, FILE *fp)
{
    my_free((void **)&line);
    fclose(fp);
}

void update_units(double val[], octet_t oct)
{
    if (oct == KILO) {
        for (int i = 0; i < 4; i++)
            val[i] *= 1024;
        return;
    }
    for (int i = 0; i < (oct - 1); i++)
        for (int y = 0; y < 4; y++)
            val[y] /= 1024;
}

void fix_len(mem_val_t *val)
{
    if (my_nbrlen(val->value) > 7) {
        val->value = val->value / 1024;
        val->oct++;
        while (my_nbrlen(val->value) > 4) {
            val->value = val->value / 1024;
            val->oct++;
        }
    }
}

void round_to_settings(mem_val_t *mem, octet_t setting)
{
    while (mem->oct < setting) {
        mem->value /= 1024;
        mem->oct += 1;
    }
}
