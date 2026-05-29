#include "../../includes/minishell.h"
#include "../../libft/libft.h"
#include <stdlib.h>

/*
** compress: run-length encodes a string
** Usage: compress <string>
** Example: compress "aaabbc"  =>  "a3b2c1"
*/
void	builtin_compress(t_command *cmd, int fd[2])
{
    char    *s;
    int     count;
    char    buf[2];
    char    *num;

    if (!cmd->args[1])
    {
        ft_putstr_fd("Usage: compress <string>\n", fd[1]);
        return ;
    }
    s = cmd->args[1];
    buf[1] = '\0';
    while (*s)
    {
        char current = *s;
        count = 0;
        while (*s == current) { count++; s++; }
        buf[0] = current;
        ft_putstr_fd(buf, fd[1]);
        num = ft_itoa(count);
        ft_putstr_fd(num, fd[1]);
        free(num);
    }
    ft_putstr_fd("\n", fd[1]);
}