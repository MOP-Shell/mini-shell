#include "../../includes/minishell.h"
#include <unistd.h>
#include <stdio.h>
#include "../../memory-allocator/allocator.h"

void	builtin_pwd(t_command *cmd)
{
	char	*path;

	(void)cmd;
	path = malloc(sizeof(char) * 4097);
	if (!path)
	{
		perror("malloc");
		return;
	}
	if (!getcwd(path, 4097))
	{
		perror("getcwd");
		free(path);
		return;
	}
	printf("%s\n", path);
	free(path);
}
