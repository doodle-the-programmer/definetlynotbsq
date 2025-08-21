NAME            = bsq
CC              = cc
CFLAGS          = -Wall -Wextra -Werror -I $(INCLUDES_DIR)
RM              = rm -f

SRCS_DIR        = ./srcs
OBJS_DIR        = ./objs
INCLUDES_DIR    = ./includes

SRCS            = $(shell find $(SRCS_DIR) -name "*.c")
OBJS            = $(patsubst $(SRCS_DIR)/%.c, $(OBJS_DIR)/%.o, $(SRCS))

all: $(NAME)

$(NAME): $(OBJS)
	@mkdir -p $(dir $(OBJS))
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJS_DIR)/%.o: $(SRCS_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) -r $(OBJS_DIR)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
