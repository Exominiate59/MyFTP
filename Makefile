##
## EPITECH PROJECT, 2025
## G-PDG-300-LIL-3-1-PDGRUSH3-13
## File description:
## Makefile
##

CXX = g++
CXXFLAGS = -Wall -Wextra -Werror -Iinclude -std=c++20

SRC = 	src/main.cpp \
		src/server.cpp \
		src/client.cpp \
		src/commands.cpp \
		src/commands/quit.cpp

OBJ := $(SRC:.cpp=.o)

NAME = myftp

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(NAME)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(DEP)

fclean: clean
	rm -f $(NAME)

re: fclean all
