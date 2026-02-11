/*
** EPITECH PROJECT, 2025
** process getter
** File description:
** process getter
*/

#include "my_top.h"

static int cmp_pid_cpu(const void *a, const void *b)
{
    const cpid_t *pa = (cpid_t *)a;
    const cpid_t *pb = (cpid_t *)b;

    if (pa->cpu < pb->cpu)
        return 1;
    if (pa->cpu > pb->cpu)
        return -1;
    return pa->pid - pb->pid;
}

void add_process_to_list(global_t *global, process_data_t *new)
{
    process_data_t *head = global->process;

    new->prev = NULL;
    if (!global->process) {
        new->prev = NULL;
        global->process = new;
        return;
    }
    while (head->next)
        head = head->next;
    head->next = new;
    new->prev = head;
}

void fetch_data(char *name, global_t *global, double cpu)
{
    process_data_t *new = calloc(1, sizeof(process_data_t));

    if (!new)
        return;
    new->pid = atoi(name);
    new->user = get_owner(name);
    get_state(name, &new->sf);
    get_stat_data(name, &new->sf);
    get_res_shr(name, &new->res, &new->shr, &new->res_save);
    round_to_settings(&new->sf.virt, global->setting.mem_proc);
    round_to_settings(&new->shr, global->setting.mem_proc);
    round_to_settings(&new->res, global->setting.mem_proc);
    new->cpu = cpu;
    get_mem_proc_info(name, new, global);
    add_process_to_list(global, new);
}

static bool check_folder_name(char *name)
{
    for (int i = 0; name[i] != '\0'; i++)
        if (name[i] < '0' || name[i] > '9')
            return FALSE;
    return TRUE;
}

static bool check_name(char *name, char *user)
{
    char *owner = NULL;

    if (!check_folder_name(name))
        return FALSE;
    if (!user)
        return TRUE;
    owner = get_owner(name);
    clean_str(&user);
    if (!owner)
        return FALSE;
    if (strcmp(owner, user) != 0) {
        free(owner);
        return FALSE;
    }
    free(owner);
    return TRUE;
}

void append_to_array(cpid_t **arr, int *size, int pid)
{
    cpid_t *new_arr = (cpid_t *)realloc(*arr, (*size + 1) * sizeof(cpid_t));

    if (!new_arr)
        return;
    new_arr[(*size)].pid = pid;
    new_arr[(*size)].cpu = 0;
    new_arr[(*size)].proc_time = 0;
    *arr = new_arr;
    (*size)++;
}

static void add_process(global_t *global, int size_list, cpid_t **pid_list)
{
    char *pid_str = NULL;
    int max = getmaxy(WINDOW(global)) - YLINE(global);
    int end;

    if (size_list == 0)
        return;
    if (POS_LIST(global) < 0)
        POS_LIST(global) = 0;
    if (POS_LIST(global) >= size_list)
        POS_LIST(global) = size_list - 1;
    end = POS_LIST(global) + max;
    if (end > size_list)
        end = size_list;
    for (int i = POS_LIST(global); i < end; i++) {
        asprintf(&pid_str, "%d", (*pid_list)[i].pid);
        fetch_data(pid_str, global, (*pid_list)[i].cpu);
        my_free((void **)&pid_str);
    }
}

void get_process(global_t *global)
{
    struct dirent *pDirent = NULL;
    DIR *pDir = NULL;

    SIZE_LIST(global, 0) = 0;
    pDir = opendir("/proc");
    if (pDir == NULL)
        return;
    for (pDirent = readdir(pDir); pDirent != NULL; pDirent = readdir(pDir)) {
        if (check_name(pDirent->d_name, global->setting.user) == FALSE)
            continue;
        append_to_array(&global->list_new, &SIZE_LIST(global, 0),
            atoi(pDirent->d_name));
    }
    closedir(pDir);
    update_cpu_array(global);
    qsort(global->list_new, SIZE_LIST(global, 0),
        sizeof(*global->list_new), cmp_pid_cpu);
    add_process(global, SIZE_LIST(global, 0), &global->list_new);
    swap_cpu_list(global);
}
