# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ltalpain <ltalpain@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/11/18 10:33:58 by ltalpain          #+#    #+#              #
#    Updated: 2026/12/02 15:06:47 by ltalpain         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -Wall -Wextra -Werror -MMD

SOURCES = ft_printf.c ft_parse.c ft_print_char.c ft_print_hex.c ft_print_nbr.c ft_print_ptr.c 

OBJECTS = $(SOURCES:.c=.o)
DEPS = $(SOURCES:.c=.d)

NAME = libftprintf.a

HEADER = -I .

all: $(NAME)

%.o: %.c Makefile
	$(CC) $(CFLAGS) $(HEADER) -c $< -o $@

$(NAME): $(OBJECTS)
	ar rcs $@ $^

.PHONY: all clean fclean re

clean :
	rm -f $(OBJECTS) $(DEPS)

fclean : clean
	rm -f $(NAME)

-include $(DEPS)

re : fclean all
