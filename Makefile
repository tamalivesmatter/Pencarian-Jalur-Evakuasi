CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -pedantic

APP = evakuasi

SRCDIR  = src
INCDIR  = include

all: $(APP)

$(APP): $(SRCDIR)/functions.cpp $(SRCDIR)/algorithms.cpp main.cpp
	$(CXX) $(CXXFLAGS) -I$(INCDIR) -o $@ $^

run: $(APP)
	./$(APP)

clean:
	rm -f $(APP)

.PHONY: all run clean
