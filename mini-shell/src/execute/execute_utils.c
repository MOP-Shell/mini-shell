#include "../../includes/minishell.h"
#include <unistd.h>
#include <sys/wait.h>
#include "../../libft/libft.h"
#include "../../includes/utils.h"
#include <sys/stat.h>

int	is_path(char *str)
{
	return ((str[0] == '.' && str[1] == '/') || str[0] == '/');
}

// int	should_run_in_child(t_command *cmd)
// {
// 	return (cmd->prev || cmd->next || !isbuiltin(cmd->args[0]));
// }

int	is_directory(char *path)
{
	struct stat	path_stat;

	if (stat(path, &path_stat) == -1)
		return (0);
	return (S_ISDIR(path_stat.st_mode));
}

char	*handle_executable_file(char *path)
{
	if (is_directory(path))
	{
		print_error(path, "is a directory");
		exit(126);
	}
	else if (access(path, F_OK) == 0)
	{
		if (access(path, X_OK) == 0)
			return (ft_strdup(path));
		print_error(path, "Permission denied");
		exit(126);
	}
	print_error(path, "No such file or directory");
	exit(127);
}
