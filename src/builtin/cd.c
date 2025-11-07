/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: facetint <facetint@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/31 15:52:07 by facetint          #+#    #+#             */
/*   Updated: 2024/04/02 17:34:43 by facetint         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "../../includes/minishell.h"
#include "../../libft/libft.h"
#include "../../memory-allocator/allocator.h"
#include "../../includes/env.h"
#include <stdlib.h>

void builtin_cd(t_command *cmd)
{
    static char prev_dir[1024] = {0}; // Stores previous directory for "cd -"
    char curr_dir[1024];
    char *target_dir = NULL;

    // Get current directory before changing
    if (!getcwd(curr_dir, sizeof(curr_dir)))
    {
        perror("minishell: cd: getcwd");
        return;
    }

    // Determine target directory
    if (!cmd->args[1]) // no argument -> go to root
        target_dir = "/";
    else if (strcmp(cmd->args[1], "-") == 0)
    {
        if (prev_dir[0] == '\0')
        {
            fprintf(stderr, "minishell: cd: no previous directory\n");
            return;
        }
        target_dir = prev_dir;
        printf("%s\n", prev_dir); // show path like bash does
    }
    else
        target_dir = cmd->args[1];

    // Try changing directory
    if (chdir(target_dir) != 0)
    {
        perror("minishell: cd");
        return;
    }

    // Update prev_dir for next "cd -"
    strncpy(prev_dir, curr_dir, sizeof(prev_dir) - 1);
    prev_dir[sizeof(prev_dir) - 1] = '\0';

    // Show new directory (optional)
    if (getcwd(curr_dir, sizeof(curr_dir)))
        printf("%s\n", curr_dir);
    else
        perror("minishell: cd: getcwd");
}