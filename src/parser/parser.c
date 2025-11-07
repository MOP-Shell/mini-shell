#include "../../libft/libft.h"
#include "../../includes/minishell.h"
#include "../../includes/utils.h"
#include "../../memory-allocator/allocator.h"

void	init_command(t_token *lexer_data, t_command **command, t_command *prev)
{
	int	arg_count;
	int	redir_count;

	arg_count = count_cmd_args(lexer_data);
	redir_count = count_cmd_redirections(lexer_data);

	// Allocate memory for command structure
	*command = malloc(sizeof(t_command));
	if (!*command)	return;
	memset(*command, 0, sizeof(t_command));

	// Allocate memory for args and redirection arrays
	(*command)->args = malloc(sizeof(char *) * (arg_count + 1));
	if (!(*command)->args)	return;
	memset((*command)->args, 0, sizeof(char *) * (arg_count + 1));

	(*command)->redirections = malloc(sizeof(t_redirection) * (redir_count + 1));
	if (!(*command)->redirections)	return;
	memset((*command)->redirections, 0, sizeof(t_redirection) * (redir_count + 1));

	(*command)->prev = prev;
	(*command)->next = NULL;
	(*command)->pid = 0;
	(*command)->input = 0;
	(*command)->output = 0;
}

static void handle_word(t_token **cur_token, t_command *cur_cmd)
{
	int arg_index = str_arr_size(cur_cmd->args);
	join_all_composed_words(cur_token, &cur_cmd->args[arg_index]);
	if(!(*cur_token))
		return;
	*cur_token = (*cur_token)->next;
}

static void handle_redirection(t_token **cur_token, t_command *cur_cmd)
{
	t_redirection new_redir;
	int redir_index = 0;

	new_redir = create_redirection_data(cur_token);
	while (cur_cmd->redirections[redir_index].redirected)
		redir_index++;
	cur_cmd->redirections[redir_index] = new_redir;

	if(!(*cur_token))
		return;
	// skip to the next token after filename
	*cur_token = (*cur_token)->next;
}

t_command *parse(t_token *lexer_data)
{
	
	t_command *head = NULL;
	t_command *cur_cmd = NULL;
	t_token   *cur_token = lexer_data;
	
	if (!cur_token)
		return (NULL);

	init_command(cur_token, &cur_cmd, NULL);
	head = cur_cmd;

	while (cur_token)
	{
		cur_token = skip_delimiters(cur_token);
		if (!cur_token)
			break;
		
		if (is_word(cur_token->type)){
			handle_word(&cur_token, cur_cmd);
		}
		
		else if (is_operator(cur_token->type) && cur_token->type != PIPE)
			handle_redirection(&cur_token, cur_cmd);

		else if (cur_token && cur_token->type == PIPE)
		{
			cur_token = cur_token->next;
			init_command(cur_token, &cur_cmd->next, cur_cmd);
			cur_cmd = cur_cmd->next;
		}

		else
			cur_token = cur_token->next;
		// print_command_list(head);
	}

	return (head);
}