/*
** EPITECH PROJECT, 2025
** clean global mem
** File description:
** clean global mem
*/

#include "my_top.h"

void clean_header(header_data_t *header)
{
    for (int i = 0; i < 5; i++)
        header->tasks[i] = 0;
    for (int i = 0; i < 4; i++)
        header->mem[i] = 0;
    for (int i = 0; i < 4; i++)
        header->swap[i] = 0;
    for (int i = 0; i < 8; i++)
        header->cpu_stat[i] = 0;
    if (header->boot_time)
        my_free((void **)&header->boot_time);
    if (header->current_time)
        my_free((void **)&header->current_time);
}

void clean_process(process_data_t **proc)
{
    process_data_t *save = NULL;

    while (*proc) {
        save = (*proc)->next;
        free((*proc)->sf.cmd);
        free((*proc)->sf.pr);
        free((*proc)->sf.ni);
        free((*proc)->sf.time);
        free((*proc)->user);
        free(*proc);
        (*proc) = save;
    }
}

void clean_global(global_t *global)
{
    clean_header(&global->header);
    clean_process(&global->process);
}
