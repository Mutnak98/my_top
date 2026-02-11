/*
** EPITECH PROJECT, 2025
** free a file
** File description:
** free a file
*/

#include "my_top.h"

void free_file(char *line, FILE *fp)
{
    my_free((void **)&line);
    fclose(fp);
}
