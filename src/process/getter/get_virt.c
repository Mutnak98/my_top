/*
** EPITECH PROJECT, 2026
** get_virt
** File description:
** get_virt
*/

#include "my_top.h"

void get_virt(char *virt_str, mem_val_t *virt)
{
    int count = 0;

    virt->value = atof(virt_str) / 1024;
    fix_len(virt);
}
