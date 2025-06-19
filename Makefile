CC = gcc
CXX = g++

CFLAGS = -Wall -Wextra -Werror -I./server/inc -I./include/ai
CXXFLAGS = -Wall -Wextra -Werror -I./include -I./include/gui -I/usr/include/SFML -std=c++17 -g3
QTFLAGS = $(shell pkg-config --cflags Qt5Core Qt5Network)
QTLIBS = $(shell pkg-config --libs Qt5Core Qt5Network)

SERVER_SRCS = server/src/main.c \
              server/src/server.c \
              server/src/map.c \
              server/src/player.c \
              server/src/resource.c \
              server/src/network.c

SERVER_OBJS = $(SERVER_SRCS:.c=.o)
SERVER_DEPS = $(SERVER_SRCS:.c=.d)

GUI_SRCS = gui/src/main.cpp \
		   gui/src/SDL.cpp \
		   gui/src/Map.cpp \
		   gui/src/Infos.cpp \
		   gui/src/Server.cpp  \
		   gui/src/Game.cpp 

GUI_OBJS = $(GUI_SRCS:.cpp=.o)
GUI_DEPS = $(GUI_SRCS:.cpp=.d)

AI_SRCS = src/ai/main.c \
          src/ai/ai.c

AI_OBJS = $(AI_SRCS:.c=.o)
AI_DEPS = $(AI_SRCS:.c=.d)

.PHONY: all clean fclean re

all: zappy_server zappy_gui zappy_ai

# Server compilation
zappy_server: $(SERVER_OBJS)
	$(CC) -o $@ $(SERVER_OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# GUI compilation
zappy_gui: $(GUI_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(GUI_OBJS) -lsfml-graphics -lsfml-window -lsfml-system -lsfml-network `sdl2-config --cflags --libs` -lSDL2_image -lSDL2_ttf

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# AI compilation (C)
zappy_ai: $(AI_OBJS)
	$(CC) -o $@ $(AI_OBJS)

clean:
	rm -f $(SERVER_OBJS) $(SERVER_DEPS) $(GUI_OBJS) $(GUI_DEPS) $(AI_OBJS) $(AI_DEPS)

fclean: clean
	rm -f zappy_server zappy_gui zappy_ai

re: fclean all
