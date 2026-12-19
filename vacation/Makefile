CC = cc -Wall -Wextra -Werror -pthread

# https://stackoverflow.com/questions/9488256/use-directory-path-of-target-in-list-of-prerequisites-in-makefile
# https://www.gnu.org/software/make/manual/make.html#Secondary-Expansion
.SECONDEXPANSION:

SRC_src = $(wildcard src/*.c)
SRC_philos = $(wildcard philos/*.c)

OBJ_src = $(patsubst %.c, obj/%.o, $(SRC_src))
OBJ_philos = $(patsubst %.c, obj/%.o, $(SRC_philos)) $(OBJ_src)

LIB_philos = lib/philos.a
NAME_makefile = -f Makefile
NAME = philo

all: $(NAME)

$(NAME): obj/$(NAME)s.o
	make $(NAME_makefile) $(LIB_$(NAME)s)
	$(CC) -o $@ $^ -L. $(LIB_$(NAME)s)

# ChatGPT recommended me this solution.
# The takes away is reading the functions for files name section of Makefile manual first
# (a.k.a. https://ftp.gnu.org/old-gnu/Manuals/make-3.79.1/html_node/make_79.html )
# if you have to manipulating the string of the files/folders name according to correct 
# format like this, for example you might want to split string as arrays of string,
# with `,` or `/` as the separators.
lib/%.a: $$(OBJ_$$(notdir $$(basename $$@)))
	@mkdir -p $(@D)
	echo $^
	ar rcs $@ $^

# *** create object files. ***
# https://stackoverflow.com/questions/1950926/create-directories-using-make-file
obj/%.o: %.c
	@mkdir -p $(@D)
	$(CC) -c $< -o $@

#-----------------------------------------------------------------------------------------------
# *** clean ***
# https://askubuntu.com/questions/802996/how-to-remove-directory-with-all-of-its-contents
clean:
	rm -r -f lib/
	rm -r -f obj/

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
