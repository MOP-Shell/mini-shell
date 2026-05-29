#include "../../includes/minishell.h"
#include "../../libft/libft.h"
#include <stdio.h>

/*
** matmul: multiplies two 2x2 matrices read from two files
** File format: 4 space-separated numbers row-major
**   e.g.  "1 2 3 4"  =>  | 1 2 |
**                         | 3 4 |
** Usage: matmul <file_a> <file_b>
*/
void	builtin_matmul(t_command *cmd, int fd[2])
{
    double  a[2][2];
    double  b[2][2];
    double  c[2][2];
    FILE    *fa;
    FILE    *fb;
    char    out[64];
    int     i;
    int     j;

    if (!cmd->args[1] || !cmd->args[2])
    {
        ft_putstr_fd("Usage: matmul <file_a> <file_b>\n", fd[1]);
        return ;
    }
    fa = fopen(cmd->args[1], "r");
    if (!fa) { ft_putstr_fd("matmul: cannot open file_a\n", 2); return ; }
    fb = fopen(cmd->args[2], "r");
    if (!fb) { ft_putstr_fd("matmul: cannot open file_b\n", 2); fclose(fa); return ; }
    if (fscanf(fa, "%lf %lf %lf %lf", &a[0][0], &a[0][1], &a[1][0], &a[1][1]) != 4)
    { ft_putstr_fd("matmul: bad format in file_a\n", 2); fclose(fa); fclose(fb); return ; }
    if (fscanf(fb, "%lf %lf %lf %lf", &b[0][0], &b[0][1], &b[1][0], &b[1][1]) != 4)
    { ft_putstr_fd("matmul: bad format in file_b\n", 2); fclose(fa); fclose(fb); return ; }
    fclose(fa);
    fclose(fb);
    i = 0;
    while (i < 2)
    {
        j = 0;
        while (j < 2)
        {
            c[i][j] = a[i][0] * b[0][j] + a[i][1] * b[1][j];
            j++;
        }
        i++;
    }
    ft_putstr_fd("Result:\n", fd[1]);
    i = 0;
    while (i < 2)
    {
        snprintf(out, sizeof(out), "  %8.4f  %8.4f\n", c[i][0], c[i][1]);
        ft_putstr_fd(out, fd[1]);
        i++;
    }
}