/*
** EPITECH PROJECT, 2025
** cpy_string
** File description:
** cpy string
*/

#include "my_lib.h"

char *my_strncpy(char *dest, char const *src, int n)
{
    int i = 0;

    for (; i < n; i++)
        dest[i] = src[i];
    dest[i] = '\0';
    return dest;
}
