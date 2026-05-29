#include <stdio.h>
#include <readline/readline.h>
#include <readline/history.h>
#include "../libft/libft.h"
#include "../includes/minishell.h"


int	main(int ac, char **av, char **envp)
{
	char	*prompt;
	char	*input;

	(void)ac;
	(void)av;
    (void)envp;

	while (1)
	{
		prompt = get_prompt();
		input = readline(prompt);
		free(prompt);
		if (!input)
			exit(0);

		if (*input)
		{
			add_history(input);
			handle_input(input);
		}
		free(input);
	}
}
