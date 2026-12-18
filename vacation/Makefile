CC = cc -Wall -Wextra -Werror -pthread

# https://stackoverflow.com/questions/9488256/use-directory-path-of-target-in-list-of-prerequisites-in-makefile
# https://www.gnu.org/software/make/manual/make.html#Secondary-Expansion
.SECONDEXPANSION:

SRC_main = $(wildcard *.c)
SRC_src = $(wildcard src/*.c)
SRC_happy_birthday = $(wildcard happy_birthday/*.c)
SRC_jotaro = $(wildcard jotaro/*.c)
SRC_philo = $(wildcard philo/*.c)
SRC_skibidi = $(wildcard skibidi/*.c)

OBJ_main = $(patsubst %.c, obj/%.o, $(SRC_main))
OBJ_src = $(patsubst %.c, obj/%.o, $(SRC_src))
OBJ_happy_birthday = $(patsubst %.c, obj/%.o, $(SRC_happy_birthday)) $(OBJ_src)
OBJ_jotaro = $(patsubst %.c, obj/%.o, $(SRC_jotaro)) $(OBJ_src)
OBJ_philo = $(patsubst %.c, obj/%.o, $(SRC_philo)) $(OBJ_src)
OBJ_skibidi = $(patsubst %.c, obj/%.o, $(SRC_skibidi)) $(OBJ_src)

LIB_happy_birthday = lib/happy_birthday.a
LIB_jotaro = lib/jotaro.a
LIB_philo = lib/philo.a
LIB_skibidi = lib/skibidi.a

# OUT_main = $(patsubst %.c, out/%.out, $(SRC_main))
# OUT_main = $(patsubst %, out/%.out, happy_birthday jotaro)
OUT_main = $(patsubst %, out/%.out, happy_birthday jotaro skibidi philo)

all: $(OUT_main)

$(OUT_main): out/%.out: obj/%.o
	@mkdir -p $(@D)
	make $(LIB_$(notdir $(basename $@)))
	$(CC) -o $@ $^ -L. $(LIB_$(notdir $(basename $@)))

# ChatGPT recommended me this solution.
# The takes away is reading the functions for files name section of Makefile manual first
# (a.k.a. https://ftp.gnu.org/old-gnu/Manuals/make-3.79.1/html_node/make_79.html )
# if you have to manipulating the string of the files/folders name according to correct 
# format like this, for example you might want to split string as arrays of string,
# with `,` or `/` as the separators.
lib/%.a: $$(OBJ_$$(notdir $$(basename $$@)))
	@mkdir -p $(@D)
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
	rm -r -f out/

re: fclean all

.PHONY: all clean fclean re
