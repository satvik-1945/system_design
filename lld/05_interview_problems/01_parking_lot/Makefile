CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic

SRCS := vehicle.cpp parking_spot.cpp floor.cpp pricing.cpp parking_lot.cpp main.cpp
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
