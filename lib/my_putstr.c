/*
** EPITECH PROJECT, 2025
** my_putstr
** File description:
** put a string
*/

#include "my_lib.h"

int my_putstr(char const *str)
{
    return (int)write(1, str, my_strlen(str));
}
