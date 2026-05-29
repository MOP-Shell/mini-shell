#include "../../includes/minishell.h"
#include "../../libft/libft.h"
#include <stdio.h>

/*
** countchar: counts frequency of every unique character in a string or file
** Usage: countchar <string>
**        countchar -f <file>
** Example: countchar "hello"  =>  h:1  e:1  l:2  o:1
*/
void	builtin_countchar(t_command *cmd, int fd[2])
{
    int     freq[256];
    int     i;
    char    buf[2];

    ft_memset(freq, 0, sizeof(freq));
    buf[1] = '\0';
    if (!cmd->args[1])
    {
        ft_putstr_fd("Usage: countchar <string> OR countchar -f <file>\n", fd[1]);
        return ;
    }
    if (ft_strcmp(cmd->args[1], "-f") == 0)
    {
        FILE *fin;
        int ch;
        if (!cmd->args[2]) { ft_putstr_fd("countchar: missing file\n", 2); return ; }
        fin = fopen(cmd->args[2], "r");
        if (!fin) { ft_putstr_fd("countchar: cannot open file\n", 2); return ; }
        while ((ch = fgetc(fin)) != EOF)
            freq[(unsigned char)ch]++;
        fclose(fin);
    }
    else
    {
        char *s = cmd->args[1];
        while (*s) freq[(unsigned char)*s++]++;
    }
    i = 0;
    while (i < 256)
    {
        if (freq[i] > 0 && i != '\n')
        {
            buf[0] = (char)i;
            ft_putstr_fd("'", fd[1]);
            ft_putstr_fd(buf, fd[1]);
            ft_putstr_fd("' : ", fd[1]);
            ft_putstr_fd(ft_itoa(freq[i]), fd[1]);
            ft_putstr_fd("\n", fd[1]);
        }
        i++;
    }
}