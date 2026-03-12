##
## EPITECH PROJECT, 2025
## G-NWP-400-LIL-4-1-myftp-15
## File description:
## Makefile
##

CXX = g++
CXXFLAGS = -Wall -Wextra -Werror -Iinclude -std=c++20

SRC = 	src/main.cpp \
		src/server.cpp \
		src/client.cpp \
		src/commands.cpp \
		src/utils.cpp \
		src/commands/user.cpp \
		src/commands/pass.cpp \
		src/commands/quit.cpp \
		src/commands/cwd.cpp \
		src/commands/cdup.cpp \
		src/commands/pwd.cpp \
		src/commands/pasv.cpp \
		src/commands/port.cpp \
		src/commands/list.cpp \
		src/commands/retr.cpp \
		src/commands/stor.cpp \
		src/commands/noop.cpp \
		src/commands/dele.cpp \
		src/commands/help.cpp 

OBJ := $(SRC:.cpp=.o)

NAME = myftp

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(NAME)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all
