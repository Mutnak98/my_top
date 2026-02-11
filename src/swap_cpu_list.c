/*
** EPITECH PROJECT, 2026
** swap_cpu_list
** File description:
** swap_cpu_list
*/

#include "my_top.h"

void swap_cpu_list(global_t *global)
{
    int malloc_size = sizeof(*global->list_last) * SIZE_LIST(global, 0);

    my_free((void **)&global->list_last);
    global->list_last = malloc(malloc_size);
    if (!global->list_last)
        return;
    for (int i = 0; i < SIZE_LIST(global, 0); i++) {
        global->list_last[i].pid = global->list_new[i].pid;
        global->list_last[i].proc_time = global->list_new[i].proc_time;
        global->list_last[i].cpu = global->list_new[i].cpu;
    }
    SIZE_LIST(global, 1) = SIZE_LIST(global, 0);
    my_free((void **)&global->list_new);
}
