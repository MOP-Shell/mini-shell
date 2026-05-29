NAME = minishell

LIBFT_DIR = ./libft
LIBFT_PATH = $(LIBFT_DIR)/libft.a

CC = gcc

FLAGS = -g -Wall -Wextra -Werror -fsanitize=address  -I/opt/homebrew/opt/readline/include -L/opt/homebrew/opt/readline/lib -lreadline  -Wno-unused-command-line-argument #-fsanitize=address

SOURCES = src/execute/execute_utils.c src/builtin/cd.c src/builtin/exit.c \
 src/builtin/pwd.c src/builtin/echo.c src/builtin/builtin.c src/builtin/skipchar.c \
 src/lexer/utils.c src/handler.c \
 src/lexer/lexer.c src/lexer/unquote.c src/lexer/lexer_utils.c src/execute/execute.c \
 src/lexer/lexer_error_message.c src/lexer/is_valid.c src/execute/error_message.c src/execute/fd_utils.c \
 src/parser/parser.c src/parser/parser_utils.c src/execute/heredoc.c \
 src/lexer/syntax_analyzer.c \
 src/redirections/redirections.c src/utils/print_command_list.c src/utils/free_command_list.c \
 src/utils/unsafe_utils.c src/utils/char_classification.c src/utils/string_utils.c \
 src/utils/quote_classification.c \
 src/builtin/builtin_rotstr.c src/builtin/builtin_stackeval.c src/builtin/builtin_palindrome.c src/builtin/builtin_caesar.c src/builtin/builtin_countchar.c src/builtin/builtin_anagram.c src/builtin/builtin_compress.c src/builtin/builtin_binary.c src/builtin/builtin_matmul.c src/builtin/builtin_wordfreq.c

MINISHELL_SOURCES = src/main.c $(SOURCES)
MINISHELL_OBJECTS = $(MINISHELL_SOURCES:.c=.o)

all: $(NAME)

$(LIBFT_PATH):
	@make bonus -C $(LIBFT_DIR) CFLAGS="$(FLAGS)"

$(NAME): $(LIBFT_PATH) $(MINISHELL_OBJECTS)
	@$(CC) $(FLAGS) -o $(NAME) $(MINISHELL_OBJECTS) $(LIBFT_PATH)
	@sleep 0.2
	@echo "$(CLEAN_CAR)$(GREEN_COLOR)Minishell compiled!$(NO_COLOR)"

%.o: %.c
	@printf "$(CLEAN_CAR)$(GREEN_COLOR)[Minishell compiling]$(BLUE_COLOR) : $(PURPLE_COLOR)$<$(NO_COLOR)"
	@$(CC) $(FLAGS) -c $< -o $@

clean:
	@printf "$(CLEAN_CAR)$(GREEN_COLOR)All object files removed.$(NO_COLOR)"
	@rm -f $(MINISHELL_OBJECTS)
	@make -C libft clean

fclean:
	@printf "$(CLEAN_CAR)$(GREEN_COLOR)All object and executable files removed.$(NO_COLOR)"
	@rm -f $(MINISHELL_OBJECTS)
	@rm -f $(NAME)
	@make -C libft fclean

re: fclean all

.PHONY: all clean fclean re

NO_COLOR		=	\x1b[0m
GREEN_COLOR		=	\x1b[32;01m
RED_COLOR		=	\x1b[31;01m
PURPLE_COLOR	=	\x1b[35m
BLUE_COLOR		=	\x1b[34;01m
CLEAN_CAR		=	\033[2K\r

OK_STRING		=	$(GREEN_COLOR)[OK]$(NO_COLOR)
ERROR_STRING	=	$(RED_COLOR)[ERRORS]$(NO_COLOR)
WARN_STRING		=	$(PURPLE_COLOR)[WARNINGS]$(NO_COLOR)
