/*
** EPITECH PROJECT, 2026
** kill proc with k input
** File description:
** kill proc with k input
*/

#include "my_top.h"
#include <signal.h>

void update_pid(global_t *global, char **pid_str, int i, int key)
{
    (*pid_str) = realloc((*pid_str), i + 2);
    (*pid_str)[i - 1] = (char)key;
    (*pid_str)[i] = '\0';
    wprintw(WINDOW(global), "%c", key);
    refresh();
    wrefresh(WINDOW(global));
}

void while_kill(global_t *global)
{
    char *pid_str = NULL;
    int i = 0;
    int key;

    nodelay(stdscr, FALSE);
    while (TRUE) {
        key = getch();
        if (key == '\n')
            break;
        if (key > '9' || key < '0')
            continue;
        i++;
        update_pid(global, &pid_str, i, key);
    }
    if (!pid_str)
        kill(global->process->pid, SIGKILL);
    else
        kill(atoi(pid_str), SIGKILL);
    global->setting.kill_proc = FALSE;
    nodelay(stdscr, TRUE);
}

void kill_proc(global_t *global)
{
    if (!global->setting.kill_proc)
        return;
    YLINE(global) = 0;
    move_down(global, 5);
    wattron(WINDOW(global), A_BOLD);
    wprintw(WINDOW(global), "PID to signal/kill [default pid = %d] ",
        global->process->pid);
    wattroff(WINDOW(global), A_BOLD);
    refresh();
    wrefresh(WINDOW(global));
    while_kill(global);
}
