/*
** EPITECH PROJECT, 2025
** my_putchar.c
** File description:
** my_putchar.c
*/

#include "my_lib.h"

int my_putchar(char c)
{
    return (int)write(STDOUT_FILENO, &c, sizeof(char));
}
