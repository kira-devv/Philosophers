
NAME = philo_bonus
CC = cc
FLAGS = -Wall -Wextra -Werror -pthread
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