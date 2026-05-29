#include "../../includes/minishell.h"
#include "../../libft/libft.h"

/*
** anagram: checks if two strings are anagrams of each other (ignores spaces/case)
** Usage: anagram <string1> <string2>
** Example: anagram "listen" "silent"  =>  YES, anagram
*/
void	builtin_anagram(t_command *cmd, int fd[2])
{
    int     freq[256];
    char    *s;
    int     i;

    if (!cmd->args[1] || !cmd->args[2])
    {
        ft_putstr_fd("Usage: anagram <string1> <string2>\n", fd[1]);
        return ;
    }
    ft_memset(freq, 0, sizeof(freq));

    // increment for string1
    s = cmd->args[1];
    while (*s)
    {
        char c = *s++;
        if (c >= 'A' && c <= 'Z') c += 32;
        if (c >= 'a' && c <= 'z')
            freq[(unsigned char)c]++;
    }
    // decrement for string2
    s = cmd->args[2];
    while (*s)
    {
        char c = *s++;
        if (c >= 'A' && c <= 'Z') c += 32;
        if (c >= 'a' && c <= 'z')
            freq[(unsigned char)c]--;
    }
    // if all zero => anagram
    i = 0;
    while (i < 256)
    {
        if (freq[i] != 0)
        {
            ft_putstr_fd("\"", fd[1]); ft_putstr_fd(cmd->args[1], fd[1]);
            ft_putstr_fd("\" and \"", fd[1]); ft_putstr_fd(cmd->args[2], fd[1]);
            ft_putstr_fd("\" are NOT anagrams\n", fd[1]);
            return ;
        }
        i++;
    }
    ft_putstr_fd("\"", fd[1]); ft_putstr_fd(cmd->args[1], fd[1]);
    ft_putstr_fd("\" and \"", fd[1]); ft_putstr_fd(cmd->args[2], fd[1]);
    ft_putstr_fd("\" ARE anagrams\n", fd[1]);
}