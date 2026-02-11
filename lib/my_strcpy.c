/*
** EPITECH PROJECT, 2025
** cpy_string
** File description:
** cpy string
*/

#include "my_lib.h"

char *my_strcpy(char *dest, char const *src)
{
    int i = 0;

    while (src[i]) {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
    return dest;
}
