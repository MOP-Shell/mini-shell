#include "../../includes/minishell.h"  // or your header where t_command, t_redirection are defined
#include <stdio.h>

static void print_redirections(t_redirection *redirs)
{
    int i = 0;

    if (!redirs)
    {
        printf("    [No redirections]\n");
        return;
    }

    while (redirs[i].redirected)
    {
        printf("    Redirection %d:\n", i);
        printf("      redirected = %s\n", redirs[i].redirected);
        printf("      redir_fd   = %d\n", redirs[i].redir_fd);
        printf("      flags      = %d (", redirs[i].flags);
        if (redirs[i].flags & INPUT)
            printf("INPUT ");
        if (redirs[i].flags & APPEND)
            printf("APPEND ");
        if (redirs[i].flags & HEREDOC)
            printf("HEREDOC ");
        printf(")\n");
        i++;
    }
}

void print_command_list(t_command *cmds)
{
    int cmd_num = 1;
    while (cmds)
    {
        printf("\n===== Command %d =====\n", cmd_num++);
        printf("Args:\n");
        if (cmds->args)
        {
            for (int i = 0; cmds->args[i]; i++)
                printf("  [%d] %s\n", i, cmds->args[i]);
        }
        else
            printf("  [No args]\n");

        printf("Input FD  : %d\n", cmds->input);
        printf("Output FD : %d\n", cmds->output);
        printf("PID       : %d\n", cmds->pid);

        printf("Redirections:\n");
        print_redirections(cmds->redirections);

        if (cmds->prev)
            printf("Prev Cmd  : Exists\n");
        else
            printf("Prev Cmd  : NULL\n");

        if (cmds->next)
            printf("Next Cmd  : Exists\n");
        else
            printf("Next Cmd  : NULL\n");

        cmds = cmds->next;
    }
    printf("\n=========================\n");
}
