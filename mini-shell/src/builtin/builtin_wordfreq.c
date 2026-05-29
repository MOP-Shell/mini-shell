#include "../../includes/minishell.h"
#include "../../libft/libft.h"
#include <stdio.h>
#include <stdlib.h>

#define MAX_WORDS     1024
#define MAX_WORD_LEN  256

/*
** wordfreq: counts word frequency in a file (hash map simulated with arrays)
** Usage: wordfreq <file>
** Example: wordfreq input.txt  =>  hello : 3 \n world : 1
*/
void	builtin_wordfreq(t_command *cmd, int fd[2])
{
    char    words[MAX_WORDS][MAX_WORD_LEN];
    int     freq[MAX_WORDS];
    int     wcount;
    FILE    *fin;
    char    buf[MAX_WORD_LEN];
    int     i;
    char    *num;

    if (!cmd->args[1])
    {
        ft_putstr_fd("Usage: wordfreq <file>\n", fd[1]);
        return ;
    }
    fin = fopen(cmd->args[1], "r");
    if (!fin) { ft_putstr_fd("wordfreq: cannot open file\n", 2); return ; }
    wcount = 0;
    ft_memset(freq, 0, sizeof(freq));
    while (fscanf(fin, "%255s", buf) == 1)
    {
        // strip trailing punctuation
        int l = ft_strlen(buf);
        while (l > 0 && (buf[l-1]=='.' || buf[l-1]==',' || buf[l-1]=='!' || buf[l-1]=='?'))
            buf[--l] = '\0';
        int found = 0;
        i = 0;
        while (i < wcount)
        {
            if (ft_strcmp(words[i], buf) == 0) { freq[i]++; found = 1; break ; }
            i++;
        }
        if (!found && wcount < MAX_WORDS)
        {
            ft_strlcpy(words[wcount], buf, MAX_WORD_LEN);
            freq[wcount++] = 1;
        }
    }
    fclose(fin);
    i = 0;
    while (i < wcount)
    {
        ft_putstr_fd(words[i], fd[1]);
        ft_putstr_fd(" : ", fd[1]);
        num = ft_itoa(freq[i]);
        ft_putstr_fd(num, fd[1]);
        free(num);
        ft_putstr_fd("\n", fd[1]);
        i++;
    }
}