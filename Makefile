NAME = peinsp
CFLAGS = -Wall -Wextra -Werror -std=c99 -g

SRC = $(wildcard src/*.c)\
	$(wildcard inc/*.h)

all: $(NAME) $(SRC)

$(NAME): 
	clang $(CFLAGS) src/main.c src/pehdr.c -o $(NAME)

clean:
	rm -f $(NAME)


install:
	@if [ "$$(id -u)" -ne 0 ]; then \
		echo "Run with sudo or as root!"; \
		exit 1; \
	fi 

	cp $(NAME) /usr/local/bin/

	@echo PE Inspector has been installed!

uninstall:
	@if [ "$$(id -u)" -ne 0 ]; then \
		echo "Run with sudo or as root!"; \
		exit 1; \
	fi 

	rm -f /usr/local/bin/$(NAME)

	@echo PE Inspector has been removed!
