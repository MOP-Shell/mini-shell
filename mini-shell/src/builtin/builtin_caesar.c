#include "../../includes/minishell.h"
#include "../../libft/libft.h"
#include <stdlib.h>

/*
** caesar: Caesar cipher — positive shift encodes, negative decodes
** Usage: caesar <shift> <string>
** Example: caesar 3 "hello"  =>  "khoor"
*/
void	builtin_caesar(t_command *cmd, int fd[2])
{
    int     shift;
    char    *s;
    char    buf[2];

    if (!cmd->args[1] || !cmd->args[2])
    {
        ft_putstr_fd("Usage: caesar <shift> <string>\n", fd[1]);
        return ;
    }
    shift = atoi(cmd->args[1]) % 26;
    if (shift < 0) shift += 26;
    buf[1] = '\0';
    s = cmd->args[2];
    while (*s)
    {
        char c = *s;
        if (c >= 'a' && c <= 'z') c = 'a' + (c - 'a' + shift) % 26;
        else if (c >= 'A' && c <= 'Z') c = 'A' + (c - 'A' + shift) % 26;
        buf[0] = c;
        ft_putstr_fd(buf, fd[1]);
        s++;
    }
    ft_putstr_fd("\n", fd[1]);
}