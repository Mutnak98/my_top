/*
** EPITECH PROJECT, 2025
** main top process
** File description:
** main top process
*/

#include "my_top.h"

void draw_column_header(global_t *global)
{
    WINDOW *win = WINDOW(global);
    int fill_with_space = getmaxx(win) - 78;

    move_down(global, 2);
    wattron(win, A_STANDOUT);
    wprintw(win, "    PID USER      PR  NI    VIRT    ");
    wprintw(win, "RES    SHR  S  %%CPU  %%MEM     TIME+ COMMAND");
    for (int i = 0; i < fill_with_space; i++)
        wprintw(win, " ");
    wattroff(win, A_STANDOUT);
    move_down(global, 1);
}

void display_virt_res_shr(global_t *global, process_data_t *proc)
{
    if (proc->sf.virt.oct != KILO)
        wprintw(WINDOW(global), "%6.1f%c ",
            proc->sf.virt.value, oct_str[proc->sf.virt.oct] + 32);
    else
        wprintw(WINDOW(global), "%7.0f ",
            proc->sf.virt.value);
    if (proc->res.oct != KILO)
        wprintw(WINDOW(global), "%5.1f%c ",
            proc->res.value, oct_str[proc->res.oct] + 32);
    else
        wprintw(WINDOW(global), "%6.0f ",
            proc->res.value);
    if (proc->shr.oct != KILO)
        wprintw(WINDOW(global), "%5.1f%c ",
            proc->shr.value, oct_str[proc->shr.oct] + 32);
    else
        wprintw(WINDOW(global), "%6.0f ",
            proc->shr.value);
}

void display_process_data(global_t *global)
{
    process_data_t *proc = global->process;

    while (proc) {
        wprintw(WINDOW(global),
            "%7d %-8s %3s %3s ",
            proc->pid,
            proc->user,
            proc->sf.pr, proc->sf.ni);
        display_virt_res_shr(global, proc);
        wprintw(WINDOW(global),
            " %c %5.1f %5.1f %9s %s",
            proc->sf.state,
            proc->cpu,
            proc->mem,
            proc->sf.time,
            proc->sf.cmd);
        move_down(global, 1);
        proc = proc->next;
    }
}

void top_process(global_t *global)
{
    draw_column_header(global);
    clean_process(&global->process);
    global->process = NULL;
    get_process(global);
    display_process_data(global);
    kill_proc(global);
}
