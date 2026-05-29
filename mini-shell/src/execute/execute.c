#include <unistd.h>
#include <sys/wait.h>
#include "../../includes/minishell.h"
#include "../../includes/utils.h"

void	handle_builtin(t_command *cmd, t_file_descriptors fds)
{
	if (cmd->args[0])
	{
		execute_builtin(cmd, (int []){fds.inp_fd, fds.out_fd});
		close_fds(fds);
	}
	if (cmd->prev || cmd->next || !isbuiltin(cmd->args[0]))
		exit(0);
}

void	handle_external(t_command *cmd, t_file_descriptors fds)
{
	char	**args;

	if (!cmd->args[0] || cmd->args[0][skip_white_spaces(cmd->args[0])] == '\0')
		exit(0);
	dup2(fds.inp_fd, STDIN_FILENO);
	dup2(fds.out_fd, STDOUT_FILENO);
	close_fds(fds);
	args = cmd->args;
	execvp(args[0], args);
	exit(127);
}

void	handle_command(t_command *cmd, int *prev_p, int *next_p)
{
	int					pid;
	t_file_descriptors	fds;

	fds = (t_file_descriptors){
		get_input_fd(prev_p, cmd),
		get_output_fd(next_p, cmd), 
		prev_p, 
		next_p
	};
	pid = 0;
	if (cmd->prev || cmd->next || !isbuiltin(cmd->args[0]))
		pid = fork();
	cmd->pid = pid;
	if (pid < 0)
		return (pid_error(prev_p, next_p));
	if (pid > 0)
		return (close_redirections(fds));
	if (fds.inp_fd < 0 || fds.out_fd < 0)
	{
		if (cmd->prev || cmd->next || !isbuiltin(cmd->args[0]))
			exit(1);
		*get_exit_status() = 1;
		return ;
	}
	if (isbuiltin(cmd->args[0]))
		handle_builtin(cmd, fds);
	else
		handle_external(cmd, fds);
}

void	wait_children(t_command *latest)
{
	int			exit_status;

	if (latest->pid == 0)
		return ;
	waitpid(latest->pid, &exit_status, 0);
	if (*get_exit_status() == 0)
		*get_exit_status() = exit_status >> 8;
	while (wait(NULL) > 0)
		;
}

void	execute(t_command *cur)
{
	t_command	*latest;
	int			*prev_p;
	int			*next_p;

	*get_exit_status() = 0;
	prev_p = NULL;
	next_p = NULL;
	while (cur)
	{
		if (prev_p)
		{
			close_pipe(prev_p);
			free(prev_p);
			prev_p = NULL;
		}
		prev_p = next_p;
		if (cur->next)
		{
			next_p = malloc(sizeof(int) * 2);
			pipe(next_p);
		}
		else
			next_p = NULL;
		handle_command(cur, prev_p, next_p);
		latest = cur;
		cur = cur->next;
	}
	if (prev_p)
	{
		close_pipe(prev_p);
		free(prev_p);
	}
	wait_children(latest);
}
