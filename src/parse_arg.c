/*
** EPITECH PROJECT, 2025
** parse arg
** File description:
** parse arg
*/

#include "my_top.h"
#include <pwd.h>

bool add_user(char *name, setting_t *setting, bool *arg_faced)
{
    *arg_faced = TRUE;
    if (getpwnam(name) == NULL)
        return TRUE;
    setting->user = strdup(name);
    if (!setting->user)
        return TRUE;
    return FALSE;
}

bool add_frame(char *str_frame, setting_t *setting, bool *arg_faced)
{
    *arg_faced = TRUE;
    setting->frame = atoi(str_frame);
    for (int i = 0; str_frame[i]; i++)
        if (str_frame[i] < '0' || str_frame[i] > '9')
            return TRUE;
    return FALSE;
}

bool add_delay(char *str_delay, setting_t *setting, bool *arg_faced)
{
    int point_count = 0;

    *arg_faced = TRUE;
    setting->delay = atof(str_delay) * 1000;
    for (int i = 0; str_delay[i]; i++) {
        if (str_delay[i] == '.' && i > 0 && str_delay[i + 1]) {
            point_count++;
            continue;
        }
        if (str_delay[i] < '0' || str_delay[i] > '9')
            return TRUE;
    }
    if (point_count > 1)
        return TRUE;
    return FALSE;
}

bool parse_arg(int ac, char **av, setting_t *setting)
{
    bool error = FALSE;
    bool arg_faced = FALSE;

    if (ac % 2 == 0)
        return TRUE;
    for (int i = 1; i < ac; i++) {
        if (strcmp(av[i], "-U") == 0)
            error = add_user(av[i + 1], setting, &arg_faced);
        if (strcmp(av[i], "-n") == 0)
            error = add_frame(av[i + 1], setting, &arg_faced);
        if (strcmp(av[i], "-d") == 0)
            error = add_delay(av[i + 1], setting, &arg_faced);
        if (!arg_faced)
            return TRUE;
        i++;
        arg_faced = FALSE;
        if (error)
            return TRUE;
    }
    return FALSE;
}
