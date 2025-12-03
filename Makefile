##
## EPITECH PROJECT, 2025
## day12
## File description:
## day12
##

CFLAGS += -g
SRC	=	src/main.c	\
	src/uid_verif.c	\
	src/file_reader.c	\
	src/group_verif.c	\
	src/uid_gid_parse.c	\
	src/parse_file.c	\
	src/analyse_format.c	\
	src/command_parser.c	\
	src/password.c	\
	src/parse_flag.c	\
	src/verification.c	\
	src/help.c	\
	src/uid_search.c	\
	src/flags.c	\

OBJ	=	main.o	\
	uid_verif.o	\
	file_reader.o	\
	group_verif.o	\
	uid_gid_parse.o	\
	parse_file.o	\
	analyse_format.o	\
	command_parser.o	\
	password.o	\
	parse_flag.o	\
	verification.o	\
	help.o	\
	uid_search.o	\
	flags.o	\

NAME	=	my_sudo

all : exe

exe: library $(OBJ)
	epiclang -o $(NAME) $(OBJ) lib/my/libmy.a -lcrypt

setuid:
	sudo chown root:root $(NAME)
	sudo chmod u+s $(NAME)

library:
	$(MAKE) -C lib/my/ all

$(OBJ): $(SRC)
	epiclang -c $(SRC) $(CFLAGS)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C lib/my/ fclean

re: fclean all
