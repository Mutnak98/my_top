/*
** EPITECH PROJECT, 2025
** my_isspace.c
** File description:
** my_isspace.c
*/

int my_isspace(int c)
{
    return (c == ' ' || c == '\f' || c == '\n' ||
        c == '\r' || c == '\t' || c == '\v');
}
