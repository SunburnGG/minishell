/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 07:41:20 by mmauchre          #+#    #+#             */
/*   Updated: 2024/11/21 02:52:37 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "libft.h"
# include "define.h"
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <limits.h>
# include <linux/limits.h>
# include <time.h>
# include <stdbool.h>
# include <fcntl.h>
# include <sys/stat.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <signal.h>
# include <sys/types.h>
# include <errno.h>
# include <dirent.h>
# include <sys/ioctl.h>

typedef struct s_cmd		t_cmd;
typedef struct s_redir		t_redir;
typedef struct s_variable	t_variable;
typedef struct s_tokens		t_tokens;
typedef struct s_env		t_env;

typedef struct s_pipex
{
	int		nb_pipes;
	int		**pfds;
}				t_pipex;

typedef enum e_rtype
{
	HEREDOC,
	OUTFILE,
	INFILE,
	APPEND,
	NEW_LINE
}				t_rtype;

typedef struct s_variable
{
	char		*value;
	t_variable	*next;
}				t_variable;

typedef struct s_redir
{
	char	*content;
	t_rtype	type;
	t_redir	*next;
}				t_redir;

typedef struct s_tokens
{
	bool		not_redir;
	char		*word;
	t_tokens	*next;
}				t_tokens;

typedef struct s_env
{
	char	*key;
	char	*value;
	bool	is_exp;
	t_env	*next;
}				t_env;

typedef struct s_cmd
{
	char		*simple_cmd;
	bool		syntaxe_error;
	char		*message_error;
	char		**args;
	t_tokens	*token;
	t_redir		*redir;
	t_cmd		*next;
}				t_cmd;

typedef struct s_data
{
	bool		simple_quote;
	bool		double_quote;
	bool		syntax_error;
	bool		error;
	char		*line;
	char		**shell_env;
	t_cmd		*cmd;
	t_env		*env;
	char		**envp;
	char		**split;
	int			exit_status;
	t_variable	*variable;
}				t_data;

extern int					g_signal;

// ARGS //
char		**create_args_array(t_cmd *table);

// ENV //
void		env_management(char **envp, t_data *data);

// LIST VARIABLE //
bool		variable_node_add_back(t_variable **lst, t_variable *new);
t_variable	*new_variable_node(void *content);

// LIST CMD //
t_cmd		*new_cmd_table_node(void *content);
bool		cmd_table_node_add_back(t_cmd **lst, t_cmd *new);
bool		build_cmd_table(t_data *data);
char		*ft_strdup_simple_cmd(char *s, t_data *data);

// LIST REDIR //
bool		create_redirection_lst(t_tokens *lst, t_redir **redirection_lst);
t_redir		*create_redirection_node(t_tokens *token, t_redir *list);
t_redir		*new_redirection_node(char *content, t_rtype type);
t_redir		*redirection_node_add_back(t_redir *lst, t_redir *new);

// REDIR TOKEN //
t_tokens	*create_redirection_token(t_tokens *lst, char *str, int *i);
t_tokens	*create_redirection_token_content(t_tokens *lst, char *str, int *i);
int			ft_strlen_redir_token_content(char *str);
char		*redirection_token_content(char *str);
char		*heredoc_token(void);
char		*append_redirect_token(void);
char		*output_redirect_token(void);
char		*input_redirect_token(void);

// REDIR TOKENIZATION //
char		*ft_strdup_redir_token_content(char *s);
int			ft_strlen_redir_token_content(char *str);
void		ft_strcpy_redir_token_content(char *dst, const char *src);
bool		create_token(char *str, t_cmd *table, t_data *data, int *i);
bool		redir_tokenization(t_tokens **lst, t_cmd *table, t_data *data);

// LIST TOKEN NODE //
bool		token_lst_add_back(t_tokens **new_lst, t_tokens *lst);
t_tokens	*new_token_node(void *content);
bool		token_node_add_back(t_tokens **lst, t_tokens *new);
bool		node_tokenization(t_data *data, t_cmd *table);

// QUOTES //
void		opening_and_closing_quotes(char c, t_data *data);
bool		quote_syntax_errors(t_data *data);
void		quotes_reset(t_data *data);
char		*remove_unnecessary_quotes(char *word, t_data *data);

// SYNTAX CHECK : PIPE / EXPAND / REDIR //
bool		pipe_syntax_errors(t_data *data);
bool		expand_has_syntax_errors(t_cmd *table, t_data *data);
int			redirection_syntax_errors(t_tokens *token);
bool		is_redirection_token(char *word);

// CORE PARSING //
bool		parsing_management(t_data *data);
bool		recursive_handle_command_node(t_data *data, t_cmd *table);

// MEM CLEAR //
void		clean_redirection_lst(t_redir *lst);
void		clean_new_and_old_token_lst(t_tokens **new, t_tokens **old);
void		clean_token_lst(t_tokens **lst);
void		clean_variable_lst(t_data *data);
void		clean_cmd_table(t_data *data);
void		clean_args(char **args);
void		clean_env(t_data *data);
void		clean_all(t_data *data);

// STRERROR //
void		memory_error(t_data *data);
void		print_syntax_error(int type);

// PRINT TEST //
void		print_cmd_table(t_data *data);
void		print_tokens(t_data *data);
void		print_variable_value(t_data *data);
void		print_array(char **array);
void		print_all(t_data *data);
void		print_lst(t_redir *lst);
void		print_lst2(t_tokens *lst);

// EXPANDS //
char		*expand_management(char *word, t_data *data);
bool		recursive_handle_expand_token(t_tokens *token, t_data *data);
bool		no_expand(char *word, t_data *data);
int			make_var_value_lst_and_calculate_len(char *var_name, t_data *data);
int			calc_var_val_brace_len(char *word, t_data *data);
int			calc_var_val_nobrace_len(char *word, t_data *data);
int			calculate_expanded_len(char *word, t_data *data);
char		*remove_dollars_before_quote(char *str, t_data *data);

// EXPANDS UTILS //
int			skip_to_closing_brace(char *word);
int			skip_to_end_of_variable(char *word);
int			ft_strlen_variable_name_without_brace(char *word);
int			ft_strlen_variable_name_with_brace(char *word);
void		ft_strncpy_variable_name(char *dest, char *src, int len);
void		increment(int *i, int *expanded_len);

// UTILS //
char		*skype_space_ptr(char *string);
void		skype_space(char *str, int *i);
void		free_old_node(t_tokens *node);
bool		have_redirections(char *str, t_data *data);

// ENVIRONMENT //
t_env		*my_env(char **envp);
void		add_env(t_env **my_env, t_env *new);
t_env		*new_env(char *var);
void		clear_env(t_env **my_env);
char		*ft_getenv(t_data *data, char *key);
int			exit_stat_cmd(t_data *data);
void		exp_chvalue(t_data *data, char *arg, int has_value);
bool		key_exists(t_data *data, char *arg);

// BUILT-INS //
int			ft_echo(t_data *data, t_cmd *cmd);
void		ft_echo2(t_data *data, char **args);
int			ft_cd(t_data *data);
int			cd_home(t_data *data);
int			ft_pwd(t_data *data);
int			ft_export(t_data *data);
void		exp_env(t_data *data);
int			ft_unset(t_data *data);
int			ft_env(t_data *data);
void		ft_exit(t_data *data);
void		exit_clean(t_data *data, int status);
void		ft_exec(t_data *data);

//	REDIRECTIONS
int			ft_redir(t_cmd *cmd);
void		ft_redirin(char *file);
void		ft_heredoc(char *end);
void		ft_redirout1(char *file);
void		ft_redirout2(char *file);

// EXEC //
void		runcmd(t_data *data);
void		runbuilt1(t_data *data);
void		ft_execve(t_data *data, t_cmd *cmd);
int			has_path(char *cmd);

// PIPEX //
void		ft_pipex(t_data *data);
int			count_nodes(t_data *data);
int			**create_pipes(int nb_pipes);
void		close_pipes(int **pfds, int nb_pipes, int id);
void		free_pipes(int **pfds, int nb_pipes);
char		*join_path(char **path, char *cmd);
t_cmd		*last_cmd(t_cmd *cmd);
int			is_builtin(t_cmd *cmd);
int			pipe_builtin(t_data *data, t_cmd *cmd);

// SIGNALS //
void		ft_signals(void);
void		sig_handler(int signum);
void		sig_chstatus(t_data *data);

// UTILS //
int			is_alpha(char c);
int			is_digit(char c);
char		*ft_strjoin(char *s1, char *s2);
char		*ft_strdup(char *str);
char		*ft_strcpy(char *dest, char *src);
void		ft_putchar_fd(char c, int fd);
void		ft_putstr_fd(char *str, int fd);
void		ft_putnbr_fd(long n, int fd);
t_cmd		*ft_lstnew(char **args);
void		ft_lstadd_back(t_cmd **lst, t_cmd *new);
void		ft_lstclear(t_cmd **lst);
double		ft_atod(char *str);
long long	ft_atoll(char *str);

// EXIT //
void		ft_strerror(int status, char *arg);

#endif