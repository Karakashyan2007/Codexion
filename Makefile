NAME = codexion
CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread
SRC = src/main.c src/parse.c src/sim_memory.c src/sim_mutex.c \
	src/threads.c src/time.c src/state.c src/monitor.c src/heap.c \
	src/dongle_locks.c src/dongles.c src/scheduler.c src/coder.c src/phases.c
OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

%.o: %.c includes/codexion.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean
	$(MAKE) all

.PHONY: all clean fclean re
