#include <stdlib.h>
#include "../../includes/minishell.h"  

void free_redirections(t_redirection *r)
{
    if (!r)
        return;
    if (r->redirected)
        free(r->redirected);
    free(r);
}

void free_command_list(t_command *cmd)
{
    t_command *tmp;
    int i;

    while (cmd)
    {
        tmp = cmd;
        cmd = cmd->next;

        
        if (tmp->args)
        {
            for (i = 0; tmp->args[i]; i++)
                free(tmp->args[i]);
            free(tmp->args);
        }

        if (tmp->redirections)
            free_redirections(tmp->redirections);

        free(tmp);
    }
}