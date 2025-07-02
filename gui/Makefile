CXX = g++

CXXFLAGS = -Wall -Wextra -Werror -I./include -I./include/gui -std=c++11 -g3 -fPIC
QTFLAGS = `pkg-config --cflags --libs Qt5Widgets Qt5Network` -lGL -lpthread

GUI_SRCS = ./src/main.cpp \
		   ./src/client.cpp \
		   ./src/worker.cpp \
		   ./src/window.cpp \
		   ./src/protocol.cpp \
		   ./src/moc_worker.cpp  \
		   ./src/moc_client.cpp

GUI_OBJS = $(GUI_SRCS:.cpp=.o)
GUI_DEPS = $(GUI_SRCS:.cpp=.d)

.PHONY: all clean fclean re

all: zappy_gui

# GUI compilation
zappy_gui: ./src/moc_client.cpp ./src/moc_worker.cpp gui

./src/moc_client.cpp: ./inc/client.hpp
	moc ./inc/client.hpp -o ./src/moc_client.cpp

./src/moc_worker.cpp: ./inc/worker.hpp
	moc ./inc/worker.hpp -o ./src/moc_worker.cpp

gui: $(GUI_SRCS)
	$(CXX) $(CXXFLAGS) -o zappy_gui $(GUI_SRCS) $(QTFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(QTFLAGS) -c $< -o $@

clean:
	rm -f $(GUI_OBJS) $(GUI_DEPS)

fclean: clean
	rm -f zappy_gui

re: fclean all
