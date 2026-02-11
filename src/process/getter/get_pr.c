/*
** EPITECH PROJECT, 2026
** get_pr
** File description:
** get_pr
*/

#include "my_top.h"

void get_pr(char **pr)
{
    if (strcmp((*pr), "-100") == 0) {
        free((*pr));
        (*pr) = my_strdup("rt");
    }
}
