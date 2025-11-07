/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_skipchar.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: <your_name> <your_email>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 by <your_name>             #+#    #+#             */
/*   Updated: 2025/11/07 by <your_name>             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"
#include "../../includes/utils.h"
#include "../../libft/libft.h"
#include <stdio.h>
#include <stdlib.h>

/**
 * skipchar: reads from one file and writes to another,
 * skipping characters by the given number.
 * Usage: skipchar <input_file> <output_file> <skip_count>
 */
void	builtin_skipchar(t_command *cmd, int fd[2])
{
	FILE	*fin;
	FILE	*fout;
	int		skip;
	int		ch;

	if (!cmd->args[1] || !cmd->args[2] || !cmd->args[3])
	{
		ft_putstr_fd("Usage: skipchar <input_file> <output_file> <skip_count>\n", fd[1]);
		return ;
	}

	fin = fopen(cmd->args[1], "r");
	if (!fin)
	{
		ft_putstr_fd("skipchar: cannot open input file: ", 2);
		ft_putstr_fd(cmd->args[1], 2);
		ft_putstr_fd("\n", 2);
		return ;
	}

	fout = fopen(cmd->args[2], "w");
	if (!fout)
	{
		ft_putstr_fd("skipchar: cannot open output file: ", 2);
		ft_putstr_fd(cmd->args[2], 2);
		ft_putstr_fd("\n", 2);
		fclose(fin);
		return ;
	}

	skip = atoi(cmd->args[3]);
	if (skip <= 0)
		skip = 1;

	while ((ch = fgetc(fin)) != EOF)
	{
		fputc(ch, fout);
		for (int i = 1; i < skip && (ch = fgetc(fin)) != EOF; i++)
			; // skip (skip - 1) characters
	}

	fclose(fin);
	fclose(fout);
	ft_putstr_fd("skipchar: processed successfully\n", fd[1]);
}
