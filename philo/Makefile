NAME            =       philo

CC              =       cc
CFLAGS          =       -Wall -Wextra -Werror

SRC_DIR         =       src
INC_DIR         =       include
OBJ_DIR         =       obj

SRCS            =       $(SRC_DIR)/main.c \
			$(SRC_DIR)/parsing.c \
			$(SRC_DIR)/init.c \
			$(SRC_DIR)/time.c \
			$(SRC_DIR)/logging.c \
			$(SRC_DIR)/actions.c \
			$(SRC_DIR)/routine.c \
			$(SRC_DIR)/monitor.c
OBJS            =       $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

all:            $(NAME)

$(NAME):        $(OBJS)
		$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
		$(CC) $(CFLAGS) -I $(INC_DIR) -c $< -o $@

$(OBJ_DIR):
		mkdir -p $(OBJ_DIR)

clean:
		rm -rf $(OBJ_DIR)

fclean:         clean
		rm -f $(NAME)

re:             fclean all

.PHONY:         all clean fclean re
