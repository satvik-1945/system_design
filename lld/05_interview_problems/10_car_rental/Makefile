CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic
APP      := app

all: $(APP)

$(APP): car_rental.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

run: $(APP)
	./$(APP)

clean:
	rm -f $(APP)
