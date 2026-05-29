#include "../../includes/minishell.h"
#include "../../libft/libft.h"
#include <stdlib.h>
#include <stdio.h>

#define STACK_MAX 256

/*
** stackeval: evaluates a postfix (RPN) math expression using a stack
** Usage: stackeval <token1> <token2> ...
** Example: stackeval 3 4 + 2 *   =>  14
** Supports: + - * /
*/
void	builtin_stackeval(t_command *cmd, int fd[2])
{
    double  stack[STACK_MAX];
    int     top;
    int     i;
    char    *tok;
    char    out[64];

    if (!cmd->args[1])
    {
        ft_putstr_fd("Usage: stackeval <postfix tokens...>\n", fd[1]);
        ft_putstr_fd("Example: stackeval 3 4 + 2 *  => (3+4)*2 = 14\n", fd[1]);
        return ;
    }
    top = 0;
    i = 1;
    while (cmd->args[i])
    {
        tok = cmd->args[i];
        if ((tok[0]=='+' || tok[0]=='-' || tok[0]=='*' || tok[0]=='/') && tok[1]=='\0')
        {
            if (top < 2) { ft_putstr_fd("stackeval: not enough operands\n", 2); return ; }
            double b = stack[--top];
            double a = stack[--top];
            if      (tok[0] == '+') stack[top++] = a + b;
            else if (tok[0] == '-') stack[top++] = a - b;
            else if (tok[0] == '*') stack[top++] = a * b;
            else if (tok[0] == '/')
            {
                if (b == 0) { ft_putstr_fd("stackeval: division by zero\n", 2); return ; }
                stack[top++] = a / b;
            }
        }
        else
            stack[top++] = atof(tok);
        i++;
    }
    if (top != 1) { ft_putstr_fd("stackeval: invalid expression\n", 2); return ; }
    snprintf(out, sizeof(out), "%g\n", stack[0]);
    ft_putstr_fd(out, fd[1]);
}