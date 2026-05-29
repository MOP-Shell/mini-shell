#include "../../includes/minishell.h"
#include "../../libft/libft.h"
#include <stdlib.h>

/*
** binary: converts a decimal integer to its binary representation
** Usage: binary <number>
** Example: binary 42  =>  101010
*/
void	builtin_binary(t_command *cmd, int fd[2])
{
    long    n;
    char    bits[65];
    int     i;
    int     is_neg;

    if (!cmd->args[1])
    {
        ft_putstr_fd("Usage: binary <decimal_number>\n", fd[1]);
        return ;
    }
    n = atol(cmd->args[1]);
    is_neg = (n < 0);
    if (is_neg) n = -n;
    if (n == 0)
    {
        ft_putstr_fd("0\n", fd[1]);
        return ;
    }
    i = 64;
    bits[i] = '\0';
    while (n > 0)
    {
        bits[--i] = '0' + (n % 2);
        n /= 2;
    }
    if (is_neg) ft_putstr_fd("-", fd[1]);
    ft_putstr_fd(&bits[i], fd[1]);
    ft_putstr_fd("\n", fd[1]);
}