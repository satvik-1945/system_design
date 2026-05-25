CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic

SRCS := pieces.cpp board.cpp player.cpp game.cpp main.cpp
OBJS := $(SRCS:.cpp=.o)
APP  := app

.PHONY: all clean run

all: $(APP)

$(APP): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

run: $(APP)
	./$(APP)

clean:
	rm -f $(OBJS) $(APP)
