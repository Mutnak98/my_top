/*
** EPITECH PROJECT, 2025
** get boot time
** File description:
** get boot time
*/

#include "my_top.h"

char *time_format(char *line, FILE *fp)
{
    int boot_time = (int)time(NULL) - atoi(line + 6);
    int days = (boot_time / 60 / 60 / 24);
    int hours = ((boot_time / 60 / 60) % 24);
    int min = ((boot_time / 60) % 60);
    char *str = malloc(50);

    if (!str)
        return NULL;
    strcpy(str, "up ");
    if (days == 1)
        sprintf((str + strlen(str)), "%d day,", days);
    if (days > 1)
        sprintf((str + strlen(str)), "%d days,", days);
    if (hours < 1)
        sprintf((str + strlen(str)), " %d min,", min);
    else
        sprintf((str + strlen(str)), " %d:%02d,", hours, min);
    free_file(line, fp);
    return str;
}

char *get_boot_time(void)
{
    char *ln = NULL;
    size_t sz = 0;
    FILE *fp = fopen(F_STAT, "r");

    if (!fp) {
        perror("Cannot open file stat");
        return NULL;
    }
    for (size_t len = getline(&ln, &sz, fp);
        len != -1; len = getline(&ln, &sz, fp)) {
        if (strncmp(ln, "btime", 5) == 0)
            return time_format(ln, fp);
    }
    free_file(ln, fp);
    return 0;
}
