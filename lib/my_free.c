/*
** EPITECH PROJECT, 2025
** my_free.c
** File description:
** my_free.c
*/

#include <stdlib.h>

void my_free(void **p)
{
    if (*p)
        free(*p);
    *p = NULL;
}
