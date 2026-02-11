##
## EPITECH PROJECT, 2025
## makefile lib
## File description:
## makefile lib
##

LIB_SRC =	my_atoi.c \
			my_putchar.c \
			my_imtoa.c \
			my_strcmp.c \
			my_strlen.c \
			my_putstr.c \
			my_free.c \
			my_compute_power_rec_float.c \
			my_iscapital.c \
			my_strncmp.c \
			my_isdigit.c \
			my_isspace.c \
			my_strncpy.c \
			my_nbrlen.c \
			my_strcpy.c \
			my_strupcase.c \
			my_strdup.c \
			my_strndup.c \
			my_strtokn.c \
			my_printf/my_printf_ascii_formatter.c \
			my_printf/my_printf_float_formatter.c \
			my_printf/my_printf_integer_formatter.c \
			my_printf/my_printf_native_formatter.c \
			my_printf/my_printf_parser.c \
			my_printf/my_printf.c

LIB_HEADERS = my_lib.h \
			  my_printf/my_printf.h

INCLUDE_PATH = ../include
INSTALLED_HEADERS = $(patsubst %.h,$(INCLUDE_PATH)/%.h,$(LIB_HEADERS))

BIN = ../bin/

LIB_PATH = $(BIN)lib

LIB = 	libmy.a

LIB_OBJ = $(patsubst %.c,$(LIB_PATH)/%.o,$(LIB_SRC))

CFLAGS = -I. -Imy_printf/
CC = epiclang

COLOR_BLUE = \033[0;34m
COLOR_YELLOW = \033[33m
COLOR_GREEN = \033[0;32m
COLOR_RED = \033[0;31m
END_COLOR = \033[0m

BOLD = $(shell tput bold)
END_BOLD = $(shell tput sgr0)

all: $(BIN) $(INCLUDE_PATH) $(LIB) $(INSTALLED_HEADERS)

$(LIB): $(LIB_OBJ)
	@ar rcs $(LIB) $(LIB_OBJ)
	@printf "$(COLOR_GREEN)[AR]	LIB COMPILED$(END_COLOR)\n"

$(LIB_PATH)/%.o: %.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@
	@printf '$(COLOR_BLUE)[CC]	$(notdir $@)$(END_COLOR)\n'

$(BIN):
	@mkdir -p $@

$(INCLUDE_PATH):
	@mkdir -p $@

$(INCLUDE_PATH)/%.h: %.h
	@mkdir -p $(INCLUDE_PATH)
	@cp $< $(INCLUDE_PATH)
	@printf '$(COLOR_YELLOW)[CP]	$(notdir $@)$(END_COLOR)\n'

clean:
	@$(RM) $(LIB) $(BIN)
	@printf '$(COLOR_RED)[CLEAN]  Binary files from LIB$(END_COLOR)\n'

fclean:	clean
	@$(RM) $(LIB)
	@printf '$(COLOR_RED)[FCLEAN] $(LIB) files$(END_COLOR)\n'
	@$(RM) -r $(INCLUDE_PATH)
	@printf '$(COLOR_RED)[FCLEAN] Headers from include$(END_COLOR)\n'
re:	fclean	all
	@printf '~~~[RE]~~~\n'
