/*
** EPITECH PROJECT, 2025
** my_strdup
** File description:
** Allocates memory and copies the
** string given as argument in it.
*/

#include "my_lib.h"

char *my_strdup(char const *src)
{
    char *dst = (char *)malloc(my_strlen(src) + 1);

    if (!dst)
        return (char *)0;
    return (char *)my_strcpy(dst, src);
}
