CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -O2

SRC = main.cpp parser.cpp matcher.cpp file_writer.cpp
OBJ = $(SRC:.cpp=.o)
EXEC = main

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f $(OBJ) $(EXEC)

.PHONY: all clean