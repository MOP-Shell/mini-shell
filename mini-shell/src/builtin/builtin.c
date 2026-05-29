#include "../../includes/minishell.h"
#include "../../libft/libft.h"

int	isbuiltin(char *cmd)
{
	if (ft_strcmp(cmd, "echo") == 0)
		return (1);
	if (ft_strcmp(cmd, "exit") == 0)
		return (1);
	if (ft_strcmp(cmd, "pwd") == 0)
		return (1);
	if (ft_strcmp(cmd, "cd") == 0)
		return (1);
	if (ft_strcmp(cmd, "skipchar") == 0)
		return (1);
	return (0);
}

void	execute_builtin(t_command *cmd, int fd[2])
{
	if (ft_strcmp(cmd->args[0], "echo") == 0)
		builtin_echo(cmd, fd);
	else if (ft_strcmp(cmd->args[0], "exit") == 0)
		builtin_exit(cmd);
	else if (ft_strcmp(cmd->args[0], "pwd") == 0)
		builtin_pwd(cmd);
	else if (ft_strcmp(cmd->args[0], "cd") == 0)
		builtin_cd(cmd);
	else if (ft_strcmp(cmd->args[0], "skipchar") == 0)   //custom command
		builtin_skipchar(cmd, fd);  
}

int	ft_strcmp(char *s1, char *s2)
{
	int	counter;

	if (!s1 || !s2)
		return (1);
	counter = 0;
	while (s1[counter] && s1[counter] == s2[counter])
		counter++;
	return (s1[counter] - s2[counter]);
}
