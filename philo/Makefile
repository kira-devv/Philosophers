# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ahalaoui <ahalaoui@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/07/11 11:10:50 by ahalaoui          #+#    #+#              #
#    Updated: 2025/07/11 11:10:51 by ahalaoui         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = philo
CC = cc
FLAGS = -Wall -Wextra -Werror -pthread
RM = rm -f

SRC_MANDATORY = main.c \
				protect.c \
				routine_1.c  \
				routine_2.c \
				routine_3.c \
				utils_1.c

HEADERS_MANDATORY = philo.h

OBJS_MANDATORY = $(SRC_MANDATORY:.c=.o)

all: $(NAME)

$(NAME): $(OBJS_MANDATORY)
	$(CC) $(FLAGS) -o $(NAME) $(OBJS_MANDATORY)

%.o: %.c $(HEADERS_MANDATORY)
	$(CC) $(FLAGS) -I. -c $< -o $@

clean:
	$(RM) $(OBJS_MANDATORY)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: clean
