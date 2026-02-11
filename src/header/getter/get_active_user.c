/*
** EPITECH PROJECT, 2025
** get user login
** File description:
** get user login
*/

#include "my_top.h"
#include <utmp.h>

int get_active_user(void)
{
    FILE *fd;
    struct utmp entry;
    int count = 0;

    fd = fopen(UTMP, "r");
    if (fd == NULL)
        return 0;
    while (fread(&entry, sizeof(struct utmp), 1, fd) == 1)
        if (entry.ut_type == USER_PROCESS)
            count++;
    fclose(fd);
    return count;
}
