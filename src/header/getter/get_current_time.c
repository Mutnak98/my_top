/*
** EPITECH PROJECT, 2025
** get current time
** File description:
** get current time
*/

#include "my_top.h"

char *get_current_time(void)
{
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    char *str = malloc(10);

    sprintf(str, "%02d:%02d:%02d",
        tm->tm_hour,
        tm->tm_min,
        tm->tm_sec);
    return str;
}
