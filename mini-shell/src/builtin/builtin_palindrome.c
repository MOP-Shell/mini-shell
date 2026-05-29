#include "../../includes/minishell.h"
#include "../../libft/libft.h"

/*
** palindrome: checks if a string is a palindrome (ignores spaces and case)
** Usage: palindrome <string>
** Example: palindrome "racecar"  =>  "racecar" is a palindrome
*/
void	builtin_palindrome(t_command *cmd, int fd[2])
{
    char    clean[1024];
    int     len;
    int     i;
    int     k;

    if (!cmd->args[1])
    {
        ft_putstr_fd("Usage: palindrome <string>\n", fd[1]);
        return ;
    }
    k = 0;
    i = 1;
    while (cmd->args[i] && k < 1023)
    {
        char *s = cmd->args[i];
        while (*s && k < 1023)
        {
            char c = *s++;
            if (c >= 'A' && c <= 'Z') c += 32;
            if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))
                clean[k++] = c;
        }
        i++;
    }
    clean[k] = '\0';
    len = k;
    int is_pal = 1;
    i = 0;
    while (i < len / 2)
    {
        if (clean[i] != clean[len - 1 - i]) { is_pal = 0; break ; }
        i++;
    }
    ft_putstr_fd("\"", fd[1]);
    ft_putstr_fd(cmd->args[1], fd[1]);
    ft_putstr_fd("\" is ", fd[1]);
    if (is_pal) ft_putstr_fd("a palindrome\n", fd[1]);
    else        ft_putstr_fd("NOT a palindrome\n", fd[1]);
}