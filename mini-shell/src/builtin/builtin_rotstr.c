#include "../../includes/minishell.h"
#include "../../libft/libft.h"
#include <stdlib.h>

/*
** rotstr: rotates a string left by N positions (circular buffer concept)
** Usage: rotstr <string> <n>
** Example: rotstr "abcdef" 2  =>  "cdefab"
*/
void	builtin_rotstr(t_command *cmd, int fd[2])
{
    char    *str;
    char    *result;
    int     len;
    int     n;
    int     i;

    if (!cmd->args[1] || !cmd->args[2])
    {
        ft_putstr_fd("Usage: rotstr <string> <n>\n", fd[1]);
        return ;
    }
    str = cmd->args[1];
    len = ft_strlen(str);
    if (len == 0) { ft_putstr_fd("\n", fd[1]); return ; }
    n = atoi(cmd->args[2]) % len;
    if (n < 0) n += len;
    result = malloc(len + 1);
    if (!result) return ;
    i = 0;
    while (i < len)
    {
        result[i] = str[(i + n) % len];
        i++;
    }
    result[len] = '\0';
    ft_putstr_fd(result, fd[1]);
    ft_putstr_fd("\n", fd[1]);
    free(result);
}