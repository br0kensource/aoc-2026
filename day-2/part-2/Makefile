CXXFLAGS ?= -std=c++23 -O2 -Wall -Wextra -g

main: main.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

run: main
	./main

clean:
	rm -f main

.PHONY: run clean
