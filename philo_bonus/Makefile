# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ahalaoui <ahalaoui@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/07/11 11:11:37 by ahalaoui          #+#    #+#              #
#    Updated: 2025/07/11 11:11:38 by ahalaoui         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = philo_bonus
CC = cc
FLAGS = -Wall -Wextra -Werror -pthread #-fsanitize=address
RM = rm -f

SRC_BONUS = main_bonus.c \
			protect_bonus.c \
			routine_2_bonus.c \
			routine_1_bonus.c \
			routine_3_bonus.c \
			utils_1_bonus.c

HEADERS_BONUS = philo_bonus.h

OBJS_BONUS = $(SRC_BONUS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS_BONUS)
	$(CC) $(FLAGS) -o $(NAME) $(OBJS_BONUS)

%.o: %.c $(HEADERS_BONUS)
	$(CC) $(FLAGS) -I. -c $< -o $@

clean:
	$(RM) $(OBJS_BONUS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: clean