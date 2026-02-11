/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** my_strlen
*/

#include "my_lib.h"

int my_strlen(char const *src)
{
    int i = 0;

    while (src[i])
        i++;
    return i;
}
