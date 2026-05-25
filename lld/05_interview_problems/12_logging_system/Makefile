CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic -pthread
APP      := app

all: $(APP)

$(APP): logging.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

run: $(APP)
	./$(APP)

clean:
	rm -f $(APP)
