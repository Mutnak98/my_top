/*
** EPITECH PROJECT, 2025
** strcmp
** File description:
** strcmp
*/

#include "my_lib.h"

int my_strcmp(char const *s1, char const *s2)
{
    int i = 0;

    if (!s1 || !s2)
        return 1;
    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i])
            return s1[i] - s2[i];
        i++;
    }
    if (s1[i] == '\0' && s2[i] != '\0')
        return -1;
    if (s1[i] != '\0' && s2[i] == '\0')
        return 1;
    return 0;
}
