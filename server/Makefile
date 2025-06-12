##
## EPITECH PROJECT, 2025
## B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
## File description:
## Makefile - Fixed version
##

SRC_LIB = src/server_setup.c \
	src/server_loop.c \
	src/gui_command.c \
	src/client_command.c \
	src/server_utils.c \
	src/incantation.c \
	src/get_notifications.c \

SRC_MAIN = src/main.c

INC_DIR = ./include
CFLAGS = -Wall -Wextra -I$(INC_DIR) -std=c99 -g3 -D_GNU_SOURCE -D_POSIX_C_SOURCE=200809L
LDFLAGS = -lm

OBJ_LIB = $(SRC_LIB:.c=.o)
OBJ_MAIN = $(SRC_MAIN:.c=.o)

NAME = zappy_server
LIB_NAME = libmy.a

all: $(NAME)

$(NAME): $(OBJ_MAIN) $(LIB_NAME)
	gcc $(SRC_MAIN) -o $(NAME) -L. -lmy $(LDFLAGS)

$(LIB_NAME): $(OBJ_LIB)
	gcc $(CFLAGS) -c $(SRC_LIB)
	ar rc $(LIB_NAME) $(OBJ_LIB)

%.o: %.c
	gcc $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ_LIB) $(OBJ_MAIN) *.o

fclean: clean
	rm -f $(NAME) $(LIB_NAME)

re: fclean all

debug: CFLAGS += -DDEBUG -fsanitize=address -fsanitize=undefined
debug: LDFLAGS += -fsanitize=address -fsanitize=undefined
debug: re

.PHONY: all clean fclean re debug