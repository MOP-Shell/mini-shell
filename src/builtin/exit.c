/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hamza <hamza@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/03 13:04:14 by facetint          #+#    #+#             */
/*   Updated: 2024/04/01 00:04:00 by hamza            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"
#include <stdlib.h>
#include "../../libft/libft.h"
#include "stdbool.h"
#include "../../includes/env.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

static int is_numeric(const char *str)
{
    int i = 0;

    if (!str)
        return (0);
    if (str[i] == '+' || str[i] == '-')
        i++;
    while (str[i])
    {
        if (!isdigit((unsigned char)str[i]))
            return (0);
        i++;
    }
    return (1);
}

void builtin_exit(t_command *cmd)
{
    int exit_code = 0;

    printf("exit\n");
    if (cmd->args[1])
    {
        if (!is_numeric(cmd->args[1]))
        {
            fprintf(stderr, "minishell: exit: %s: numeric argument required\n", cmd->args[1]);
            exit_code = 2;
        }
        else if (cmd->args[2])
        {
            fprintf(stderr, "minishell: exit: too many arguments\n");
            return ; // Do NOT exit yet
        }
        else
            exit_code = atoi(cmd->args[1]);
    }
    // Free all shell resources if needed
    // free_all_data();  <-- implement this to free memory, close fds, etc.
    exit(exit_code);
}