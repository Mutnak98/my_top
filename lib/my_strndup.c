/*
** EPITECH PROJECT, 2025
** my_strdup
** File description:
** Allocates memory and copies the
** string given as argument in it.
*/

#include "my_lib.h"

char *my_strndup(char const *src, int n)
{
    char *dst = (char *)malloc(n + 1);

    if (!dst)
        return (char *)0;
    return (char *)my_strncpy(dst, src, n);
}
