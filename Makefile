##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## build my_top
##

SRC	=   src/parse_arg.c \
		src/clean_global.c \
		src/handle_event.c \
		src/utils.c \
		src/helper.c \
		src/swap_cpu_list.c \
		src/header/header.c \
		src/process/process.c \
		src/header/getter/get_current_time.c \
		src/header/getter/get_boot_time.c \
		src/header/getter/get_load_avg.c \
		src/header/getter/get_active_user.c \
		src/header/getter/get_tasks.c \
		src/header/getter/get_mem_info.c \
		src/header/getter/get_swap_info.c \
		src/header/getter/get_cpu_stat.c \
		src/process/getter/get_process.c \
		src/process/getter/get_virt.c \
		src/process/getter/get_stat_data.c \
		src/process/getter/get_proc_start.c \
		src/process/getter/get_pr.c \
		src/process/getter/get_state.c \
		src/process/getter/get_owner.c \
		src/process/getter/get_res_shr.c \
		src/process/getter/get_mem_proc_info.c \
		src/process/getter/get_cpu_proc_info.c \
		src/kill_proc/kill_proc.c

LIB = lib/libmy.a

BIN = bin/

SRC_PATH = $(BIN)src

OBJ = $(patsubst src/%.c,$(SRC_PATH)/%.o,$(SRC))

SRC_HEADERS = src/process/process.h \
			  src/header/header.h \
			  src/my_top.h

INCLUDE_PATH = include
INSTALLED_HEADERS = $(patsubst %.h,$(INCLUDE_PATH)/%.h,$(SRC_HEADERS))

CFLAGS = -I$(INCLUDE_PATH)
CC = epiclang
MAIN = my_top

LDLIBS = -lmy -lm -lncurses -lcsfml-system

COLOR_BLUE = \033[0;34m
COLOR_YELLOW = \033[33m
COLOR_GREEN = \033[0;32m
COLOR_RED = \033[0;31m
END_COLOR = \033[0m

BOLD = $(shell tput bold)
END_BOLD = $(shell tput sgr0)
CN = "VOID"

all: $(BIN) $(MAIN)

$(MAIN): $(LIB) $(INSTALLED_HEADERS) $(OBJ)
	@printf "$(COLOR_GREEN)[COMPILED] SRC COMPILED$(END_COLOR)\n"
	@$(CC) $(MAIN).c $(OBJ) $(CFLAGS) -Llib $(LDLIBS) -o $(MAIN)

$(SRC_PATH)/%.o: src/%.c
	@mkdir -p $(dir $@)
	@printf '$(COLOR_BLUE)[CC]	$(notdir $@)$(END_COLOR)\n'
	@$(CC) $(CFLAGS) -c $< -o $@

$(LIB):
	@make -C lib/

$(BIN):
	@mkdir -p $@

$(INCLUDE_PATH)/%.h: %.h
	@cp $< $(INCLUDE_PATH)
	@printf '$(COLOR_YELLOW)[CP]	$(notdir $@)$(END_COLOR)\n'

clean:
	@$(RM) -rf $(BIN)
	@printf '$(COLOR_RED)[CLEAN]  Binary files / folders$(END_COLOR)\n'

fclean:	clean
	@make fclean -C lib/
	@printf '$(COLOR_RED)[FCLEAN] Headers from include$(END_COLOR)\n'
	@$(RM) $(MAIN)
	@printf '$(COLOR_RED)[FCLEAN] $(MAIN) files$(END_COLOR)\n'

commit: fclean
	@git add .
	@printf '$(COLOR_GREEN)[ADD]	Add all files$(END_COLOR)\n'
	@if git commit -m "$(CN)" > /dev/null 2>&1; then \
		printf '$(COLOR_GREEN)[OK] 	Commit : "$(CN)"$(END_COLOR)\n'; \
	else \
		printf '$(COLOR_RED)[WARN] 	Commit failed$(END_COLOR)\n'; \
	fi
	@git status

re:	fclean	all
	@printf '~~~[RE]~~~\n'
