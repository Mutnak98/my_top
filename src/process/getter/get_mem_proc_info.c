/*
** EPITECH PROJECT, 2026
** get_mem_proc
** File description:
** get_mem_proc
*/

#include "my_top.h"

void get_mem_proc_info(char *name, process_data_t *proc, global_t *global)
{
    double total_mem = (proc->res_save / 1024) / global->header.mem_mega[0];
    double total_mem_prct = total_mem * 100;

    proc->mem = total_mem_prct;
}
