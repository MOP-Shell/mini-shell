#include <stdio.h>
#include <readline/readline.h>
#include <readline/history.h>
#include "../libft/libft.h"
#include "../includes/minishell.h"
#include "../memory-allocator/allocator.h"
#include "../includes/env.h"


int	main(int ac, char **av, char **envp)
{
	char	*prompt;
	char	*input;

	(void)ac;
	(void)av;
    (void)envp;

	register_signal_handler();
	while (1)
	{
		g_signal_type = PROMPT;
		prompt = get_prompt();
		input = readline(prompt);
		// printf("Input: %s\n", input);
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
