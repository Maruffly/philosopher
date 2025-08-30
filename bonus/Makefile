NAME = philo_bonus

CC = cc -Wall -Wextra -Werror -g

INC = -I ./philo_bonus.h

SRC_FILES = main.c clean_free.c routines.c utils.c init.c parsing.c utils_philo.c

SRC_DIR = ./src/

SRC = $(addprefix $(SRC_DIR), $(SRC_FILES))

OBJ = $(SRC:.c=.o)

RM = rm -rf

all: $(NAME)

$(NAME): $(OBJ)
	@echo "$(CYAN)$(BOLD)$(NAME)$(RESET) $(GREEN)building files..$(RESET)"
	@$(CC) $(INC) $(SRC) -o $(NAME)
	@echo "$(CYAN)$(BOLD)$(NAME)$(RESET) $(GREEN) $(BLINK)executable created!$(RESET)"

clean:
	@$(RM) $(OBJ) $(OBJ_BONUS)
	@echo "$(GREEN)$(BLINK)Cleaning OK!$(RESET)"

fclean: clean
	$(RM) $(NAME) $(NAME_BONUS)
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
