##
## EPITECH PROJECT, 2025
## G-PDG-300-LIL-3-1-PDGRUSH3-13
## File description:
## Makefile
##

CXX = epiclang
CPPFLAGS = -Wall -Wextra -Werror -Iinclude

SRC = 	src/main.c \
		src/server.c \
		src/client.c

OBJ := $(SRC:.c=.o)

NAME = myftp

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(CPPFLAGS) $(OBJ) -o $(NAME)

clean:
	rm -f $(OBJ) $(DEP)

fclean: clean
	rm -f $(NAME)

re: fclean all
