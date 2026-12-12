# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/11/19 10:03:37 by pakiki            #+#    #+#              #
#    Updated: 2026/11/22 17:53:54 by pakiki           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = libftprintf.a
LIBFT_DIR = libft
LIBFT = ${LIBFT_DIR}/libft.a
SRCS = helper1.c ft_printf.c
OBJECTS = ${SRCS:.c=.o}
CC = cc
CFLAGS = -Wall -Wextra -Werror -I. -I${LIBFT_DIR}
all: ${NAME}
$(LIBFT):
	${MAKE} -C ${LIBFT_DIR}
%.o: %.c ft_printf.h
	${CC} ${CFLAGS} -c $< -o $(<:.c=.o)
${NAME}: ${LIBFT} ${OBJECTS}
	cp $(LIBFT) ${NAME}
	ar rcs ${NAME} ${OBJECTS}
clean:
	rm -f ${OBJECTS}
	${MAKE} -C ${LIBFT_DIR} clean
fclean: clean
	rm -f ${NAME}
	${MAKE} -C ${LIBFT_DIR} fclean
re: fclean
	$(MAKE) all
