#include "../../libft/libft.h"
#include "../../includes/minishell.h"
#include <stdio.h>
#include "../../includes/utils.h"
#include "../../includes/char_classification.h"

t_token_type	get_meta_token_type(const char *input)
{
	if (!input || !*input)
		return (UNKNOWN);
	if (input[0] == '>')
	{
		if (input[1] == '>')
			return (APPEND_REDIRECTION);
		return (OUTPUT_REDIRECTION);
	}
	if (input[0] == '<')
	{
		if (input[1] == '<')
			return (HEREDOC_REDIRECTION);
		return (INPUT_REDIRECTION);
	}
	if (input[0] == '|')
		return (PIPE);
	return (UNKNOWN);
}

void	word_state(t_token **lexer_data, char *input, int *const i)
{
	t_token	token;
	int		start_i;

	start_i = *i;
	if (input[*i] == DOUBLE_QUOTE)
	{
		token.type = DOUBLE_QUOTED_WORD;
		*i += find_char(&input[*i + 1], DOUBLE_QUOTE) + 1;
	}
	else if (input[*i] == SINGLE_QUOTE)
	{
		token.type = SINGLE_QUOTED_WORD;
		*i += find_char(&input[*i + 1], SINGLE_QUOTE) + 1;
	}
	else
	{
		if (input[*i] == '$'){
			(*i)++;
			while (is_name_char(input[*i]))
				(*i)++;
		} else {
			while ((is_unquoted_word_char(input[*i]) || is_escaped(input, *i)) && input[*i] != '$')
				(*i)++;
		}
		token.type = UNQUOTED_WORD;
		(*i)--;
	}
	token.value = ft_substr(input, start_i, *i - start_i + 1);
	if (ft_strlen(token.value) > 0)
		lexer_data_append(lexer_data, lexer_data_new(token));
	return ;
}

void	operator_state_l(t_token **lexer_data,
	char *input, int *const i)
{
	int		length;
	t_token	token;

	token.type = get_meta_token_type(&input[*i]);
	if (token.type == PIPE || token.type == OUTPUT_REDIRECTION
		|| token.type == INPUT_REDIRECTION)
		length = 1;
	else if (token.type == APPEND_REDIRECTION
		|| token.type == HEREDOC_REDIRECTION)
		length = 2;
	else
		return ;
	*i = *i + length - 1;
	token.value = NULL;
	lexer_data_append(lexer_data, lexer_data_new(token));
	return ;
}

t_token	*lex(char *input)
{
	int				i;
	t_token			*token_list;
	token_list = NULL;
	i = skip_white_spaces(input);
	if(input[i]){
		word_state(&token_list, input, &i);
		i++;
	}
	while (input[i])
	{
		{
			int		skipped_spaces = skip_white_spaces(&input[i]);
			char	next_non_whitespace = input[i + skipped_spaces];			
			
			if (next_non_whitespace == '\0')
				break;
			if (skipped_spaces != 0)
			{
				t_token		token;
				i = i + skipped_spaces;
				token.value = NULL;
				token.type = DELIMITER;
				lexer_data_append(&token_list, lexer_data_new(token));
			}

			if (is_meta_char(next_non_whitespace))
				operator_state_l(&token_list, input, &i);
			else
				word_state(&token_list, input, &i);

			i++;
		}
	}
	return (token_list);
}