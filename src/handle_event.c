/*
** EPITECH PROJECT, 2025
** event my_top
** File description:
** event my_top
*/

#include "my_top.h"

void scroll_top(int key, global_t *global)
{
    if (key == 'A' && POS_LIST(global) > 0)
        POS_LIST(global)--;
    if (key == 'B')
        POS_LIST(global)++;
}

void unit_mem_info(int key, global_t *global)
{
    if (key == 'E')
        global->setting.mem_units = (global->setting.mem_units + 1) % (EXA + 1);
    if (key == 'e')
        global->setting.mem_proc = (global->setting.mem_proc + 1) % (PETA + 1);
}

bool handle_event(global_t *global)
{
    int key = getch();

    if (key == 'q')
        return TRUE;
    scroll_top(key, global);
    unit_mem_info(key, global);
    if (key == 'k')
        global->setting.kill_proc = TRUE;
    if (key == 'A' || key == 'B' || key == 'E' || key == 'e' || key == 'k') {
        top_header(global);
        top_process(global);
        clean_global(global);
        refresh();
        wrefresh(WINDOW(global));
    }
    return FALSE;
}
