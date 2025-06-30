CXX = g++

CXXFLAGS = -Wall -Wextra -Werror -I./include -I./include/gui -std=c++11 -g3 -fPIC
QTFLAGS = `pkg-config --cflags --libs Qt5Widgets Qt5Network` -lGL -lpthread

GUI_SRCS = gui/src/main.cpp \
		   gui/src/client.cpp \
		   gui/src/worker.cpp \
		   gui/src/window.cpp \
		   gui/src/protocol.cpp \
		   gui/src/moc_worker.cpp  \
		   gui/src/moc_client.cpp

GUI_OBJS = $(GUI_SRCS:.cpp=.o)
GUI_DEPS = $(GUI_SRCS:.cpp=.d)

.PHONY: all clean fclean re

all: zappy_gui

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

clean:
	rm -f $(GUI_OBJS) $(GUI_DEPS)

fclean: clean
	rm -f zappy_gui

re: fclean all
