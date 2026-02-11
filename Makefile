# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: user <user@student.42.fr>                 +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/01/08                                #+#    #+#              #
#    Updated: 2026/01/08                                ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = ft_ls
CC = gcc
CFLAGS = -Wall -Wextra -Werror

# Папки
SRCS = $(wildcard src/*.c) \
	   $(wildcard src/options/*.c) \
       $(wildcard src/display/*.c) \
       $(wildcard src/utils/*.c)
OBJS = $(SRCS:.c=.o)

LIBFT = libft/libft.a
LIBFT_INC = -Ilibft/includes

INC = -I includes $(LIBFT_INC)

# ========================
# ======= RULES ==========
# ========================

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME) -lacl

$(LIBFT):
	$(MAKE) -C libft

%.o: %.c
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

clean:
	$(MAKE) -C libft clean
	rm -f $(OBJS)

fclean: clean
	$(MAKE) -C libft fclean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
