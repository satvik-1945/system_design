CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic

SRCS := bank.cpp dispenser.cpp atm_state.cpp atm.cpp main.cpp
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
