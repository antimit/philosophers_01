NAME     := philo
CC       := cc
CFLAGS   := -Wall -Wextra -Werror -pthread
INC_DIR  := include
SRC_DIR  := src
OBJ_DIR  := objects

SRCS := \
	$(SRC_DIR)/eat_actions.c \
	$(SRC_DIR)/fork_actions.c \
	$(SRC_DIR)/get_data.c \
	$(SRC_DIR)/get_philo.c \
	$(SRC_DIR)/init.c \
	$(SRC_DIR)/input_check.c \
	$(SRC_DIR)/main.c \
	$(SRC_DIR)/philo_monitor.c \
	$(SRC_DIR)/philo_routine.c \
	$(SRC_DIR)/philo_setters.c \
	$(SRC_DIR)/philo_utils.c \
	$(SRC_DIR)/philo.c \
	$(SRC_DIR)/threads.c \
	$(SRC_DIR)/time_utils.c

OBJS := $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -I$(INC_DIR) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
