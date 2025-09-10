# **************************************************************************** #
#                                   PIPEX                                      #
# **************************************************************************** #

NAME        = pipex

CC          = cc
CFLAGS      = -Wall -Wextra -Werror -g
RM          = rm -f

LIBFT_DIR   = libft
LIBFT       = $(LIBFT_DIR)/libft.a

SRC         = main.c \
              pipex_init.c \
              child_process.c \
              file_utils.c \
              execute.c \
              utils.c \
              joinfree_utils.c \
              setup.c

OBJ         = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJ) $(LIBFT) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -I. -I$(LIBFT_DIR) -c $< -o $@

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

clean:
	$(RM) $(OBJ)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	$(RM) $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
