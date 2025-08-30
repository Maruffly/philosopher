NAME = philo

CC = cc -Wall -Wextra -Werror

INC = -I ./philo.h

SRC_FILES = main.c utils.c threads.c parsing.c init.c utils_philo.c error_free.c philo_state.c

SRC_DIR = ./src/

SRC = $(addprefix $(SRC_DIR), $(SRC_FILES))

OBJ = $(SRC:.c=.o)

RM = rm -rf

all: $(NAME)

$(NAME): $(OBJ)
	@echo "$(CYAN)$(BOLD)$(NAME)$(RESET) $(GREEN)building files..$(RESET)"
	@$(CC) $(INC) $(SRC) -o $(NAME)
	@echo "$(CYAN)$(BOLD)$(NAME)$(RESET) $(GREEN)$(BLINK)executable created!$(RESET)"

clean:
	@$(RM) $(OBJ)
	@echo "$(GREEN)$(BLINK)Cleaning OK!$(RESET)"

fclean: clean
	$(RM) $(NAME)
	@echo "$(GREEN)$(BLINK)Fcleaning OK!$(RESET)"

re: fclean all

.PHONY: all clean fclean re bonus


# COLORS
RED = \033[31m
GREEN = \033[32m
YELLOW = \033[33m
BLUE = \033[34m
MAGENTA = \033[35m
CYAN = \033[36m
BOLD = \033[1m
RESET = \033[0m
BLINK = \033[5m
