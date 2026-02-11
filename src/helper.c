/*
** EPITECH PROJECT, 2025
** helper
** File description:
** helper
*/

#include "my_top.h"

int helper(void)
{
    printf("Usage:\n");
    printf("\ttop [options]\n\n");
    printf("Options:\n");
    printf("\t-d, =SECS\t\titerative delay as SECS [.TENTHS]\n");
    printf("\t-n, =NUMBER\t\texit on maximum iterations NUMBER\n");
    printf("\t-U, =USER\t\tshow only processes owned by USER\n");
    printf("\t-h,\t\t\tdisplay this help text, then exit\n\n");
    printf("Bind:\n");
    printf("\te:\t\tcycle through different units of memory for processes\n");
    printf("\tE:\t\tcycle through different units of memory for the system\n");
    printf("\tUp / Dn arrow:\tscroll through your process list\n");
    printf("\tk:\t\topen a prompt to send a signal to a process\n");
    return 1;
}
