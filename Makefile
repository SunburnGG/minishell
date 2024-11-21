CC				=	cc

FLAGS			=	-Wall -Wextra -Werror -MMD -MP -g3 #-fsanitize=address

NAME			=	minishell

LDLIBS			=	-lft -lreadline

LIB				= 	libft/libft.a

LIB_PATH		=	-L libft/

LIBFT_INCLUDE	=	-Ilibft/

INCLUDEPATH		=	./include/

SRC_PARSE_PATH	=	./src/parsing/

SRC_EXEC_PATH	=	./src/exec/

OBJ_DIR			=	./obj/

DEP_DIR			=	./dep/

PARSE_FILE		=	main.c						\
					utils.c						\
					clean.c						\
					clean_utils.c 				\
					error.c						\
					build_cmd_table.c			\
					cmd_table_utils.c 			\
					parsing.c					\
					quote.c						\
					token_node.c				\
					syntax_pipe_and_quote.c		\
					syntax_redirections.c		\
					create_token.c 				\
					create_args.c 				\
					variable_node.c				\
					calculate_expand.c 			\
					expand_utils2.c				\
					expand_utils.c				\
					expand.c					\
					remove_quotes.c				\
					redirections_token.c		\
					redirections_tokenization.c \
					redirection_list.c			\
					redirection_node.c			\
					redirections_utils.c 		\
					
EXEC_FILE		=	ft_echo.c 					\
					ft_echo_utils.c 			\
					ft_exec.c 					\
					ft_redir.c					\
					ft_redirin.c				\
					ft_redirout.c				\
					ft_heredoc.c 				\
					ft_export.c 				\
					ft_export_utils.c			\
					ft_export_utils2.c			\
					ft_unset.c 					\
					my_utils.c 					\
					my_utils2.c 				\
					my_utils3.c 				\
					ft_pipex.c					\
					runcmd.c					\
					my_env.c 					\
					my_env_utils.c				\
					ft_pipex_utils.c			\
					signals.c					\
					exit_status.c				\
					ft_exit.c					\
					ft_atoill.c					\
					ft_atoll.c					\
					ft_cd.c						\
					ft_cd_utils.c				\
					ft_pwd.c					\
					ft_env.c					\

SRC_PARSE		=	$(addprefix $(SRC_PARSE_PATH), $(PARSE_FILE))

SRC_EXEC		=	$(addprefix $(SRC_EXEC_PATH), $(EXEC_FILE))

OBJ_PARSE		=	$(patsubst $(SRC_PARSE_PATH)%.c, $(OBJ_DIR)%.o, $(SRC_PARSE))

OBJ_EXEC		=	$(patsubst $(SRC_EXEC_PATH)%.c, $(OBJ_DIR)%.o, $(SRC_EXEC))

DEP_PARSE		=	$(patsubst $(SRC_PARSE_PATH)%.c, $(DEP_DIR)%.d, $(SRC_PARSE))

DEP_EXEC		=	$(patsubst $(SRC_EXEC_PATH)%.c, $(DEP_DIR)%.d, $(SRC_EXEC))

DEP				=	$(DEP_PARSE) $(DEP_EXEC)

$(NAME): $(OBJ_PARSE) $(OBJ_EXEC) $(LIB)
	@$(CC) $(FLAGS) $(OBJ_PARSE) $(OBJ_EXEC) $(LIB_PATH) $(LIBFT_INCLUDE) $(LDLIBS) -o $(NAME)
	@echo "minishell compiled."
	
$(OBJ_DIR)%.o: $(SRC_PARSE_PATH)%.c | $(OBJ_DIR) $(DEP_DIR)
	@$(CC) $(FLAGS) -I$(INCLUDEPATH) $(LIBFT_INCLUDE) -c $< -o $@
	@mv $(@:.o=.d) $(DEP_DIR)

$(OBJ_DIR)%.o: $(SRC_EXEC_PATH)%.c | $(OBJ_DIR) $(DEP_DIR)
	@$(CC) $(FLAGS) -I$(INCLUDEPATH) $(LIBFT_INCLUDE) -c $< -o $@
	@mv $(@:.o=.d) $(DEP_DIR)

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

$(DEP_DIR):
	@mkdir -p $(DEP_DIR)

libft/libft.a:
	@$(MAKE) -C libft

all: $(NAME)

clean:
	@rm -f $(OBJ_PARSE) $(OBJ_EXEC) $(DEP)
	@rmdir $(OBJ_DIR) $(DEP_DIR) 2>/dev/null || true
	@$(MAKE) -C libft clean
	@echo "cleaned obj/dep."
	
fclean: clean
	@rm -f $(NAME) 
	@$(MAKE) -C libft fclean
	@echo "cleaned binary."

re : fclean all

-include $(DEP)

#valgrind --trace-children=yes --leak-check=full --show-leak-kinds=all --track-fds=yes --log-file=outfile --suppressions=valgrind.supp ./minishell

.PHONY: clean fclean all re bonus