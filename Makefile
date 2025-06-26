CC = gcc
CXX = g++

CFLAGS = -Wall -Wextra -Werror -I./server/inc -I./include/ai
CXXFLAGS = -Wall -Wextra -Werror -I./include -I./include/gui -std=c++11 -g3 -fPIC
QTFLAGS = `pkg-config --cflags --libs Qt5Widgets Qt5Network` -lGL -lpthread

SERVER_SRCS = server/src/main.c \
              server/src/server.c \
              server/src/map.c \
              server/src/player.c \
              server/src/resource.c \
              server/src/network.c

SERVER_OBJS = $(SERVER_SRCS:.c=.o)
SERVER_DEPS = $(SERVER_SRCS:.c=.d)

GUI_SRCS = gui/src/main.cpp \
		   gui/src/client.cpp \
		   gui/src/worker.cpp \
		   gui/src/window.cpp \
		   gui/src/protocol.cpp \
		   gui/src/moc_worker.cpp  \
		   gui/src/moc_client.cpp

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
zappy_gui: gui/src/moc_client.cpp gui/src/moc_worker.cpp gui

gui/src/moc_client.cpp: gui/inc/client.hpp
	moc gui/inc/client.hpp -o gui/src/moc_client.cpp

gui/src/moc_worker.cpp: gui/inc/worker.hpp
	moc gui/inc/worker.hpp -o gui/src/moc_worker.cpp

gui: $(GUI_SRCS)
	$(CXX) $(CXXFLAGS) -o zappy_gui $(GUI_SRCS) $(QTFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(QTFLAGS) -c $< -o $@

# AI compilation (C)
zappy_ai: $(AI_OBJS)
	$(CC) -o $@ $(AI_OBJS)

clean:
	rm -f $(SERVER_OBJS) $(SERVER_DEPS) $(GUI_OBJS) $(GUI_DEPS) $(AI_OBJS) $(AI_DEPS)

fclean: clean
	rm -f zappy_server zappy_gui zappy_ai

re: fclean all
