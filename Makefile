# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: alde-alm <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/11/19 13:02:45 by alde-alm          #+#    #+#              #
#    Updated: 2025/02/04 18:20:31 by alde-alm         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Compilador / flags / variaveis

NAME =	push_swap
CC =	gcc
CFLAGS =	-Wall -Wextra -Werror -g
AR =	ar -rcs
RM =	rm -f
NORMINETTE =	norminette ./*.c ./*.h
VALGRIND =	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes
GDB =	gdb -q --tui

# Arquivos de origem
SRCS =	push_swap.c parsing.c utils.c ft_printf.c ft_print_int.c swap.c push.c rotate.c reverse_rotate.c sort_sm_md.c radix_sort.c operations.c ft_split.c ft_strlcpy.c

# Arquivos de objeto
OBJS =	$(SRCS:.c=.o)

# Regra para compilar arquivos .c em .o
.c.o:
	@$(CC) $(CFLAGS) -c $< -o $@

# Regra para compilar a biblioteca principal
all:	$(NAME)

# Regra para criar a biblioteca 'push_swap.a'
$(NAME):	$(OBJS)
	@echo "\n--Compiling--"
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@echo "\033[33mPush Swap Compiled.\033[0m\n"

norm:
	@$(NORMINETTE)
# Regra para executar e rodar o valgrind
val:	$(NAME)
	@$(VALGRIND) ./$(NAME) $(ARGS) 

# Regra para abrir o gdb
gdb:	$(NAME)
	$(GDB) ./$(NAME)
	
# Limpeza dos arquivos objeto
clean:
	@${RM} $(OBJS)
	
# Limpeza completa, incluindo a biblioteca	
fclean:	clean
	@$(RM) $(NAME)
	@echo "\n\033[91mDeleting Everything.\033[0m\n"
	
# Recompila tudo
re:	fclean all

# Marcas de alvo
.PHONY:	all clean fclean re

OS = $(shell uname)

size ?= 10

ifeq ($(OS),Linux)
CHECKER = valgrind ./push_swap $(ARG) | ./checker_linux $(ARG)
else
CHECKER = ./push_swap $(ARG) | ./checker_Mac $(ARG)
endif

test:
	@$(eval ARG = $(shell seq -1000 1000 | shuf -n $(size)))
	@echo "Checker result: "
	$(CHECKER)
	@echo "Instructions count: "
	@./push_swap $(ARG) | wc -l
