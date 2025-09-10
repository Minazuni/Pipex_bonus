/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_process.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ko-mahon <ko-mahon@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 10:00:00 by ko-mahon          #+#    #+#             */
/*   Updated: 2025/09/10 12:04:55 by ko-mahon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	create_child_processes(t_pipex *data)
{
	int	i;
	int	j;

	i = 0;
	while (i < data->cmd_count)
	{
		data->pids[i] = fork();
		if (data->pids[i] < 0)
		{
			j = 0;
			while (j < i)
			{
				kill(data->pids[j], SIGTERM);
				j++;
			}
			perror("fork");
			return (0);
		}
		if (data->pids[i] == 0)
			execute_child(data, i);
		i++;
	}
	return (1);
}

void	execute_child(t_pipex *data, int cmd_index)
{
	int	cmd_arg_index;

	if (cmd_index == 0)
		setup_first_child(data);
	else if (cmd_index > 0 && cmd_index < (data->cmd_count - 1))
		setup_middle_child(data, cmd_index);
	else if (cmd_index == (data->cmd_count - 1))
		setup_last_child(data);
	// Calcul correct de l'index des commandes
	if (data->here_doc)
		cmd_arg_index = 3 + cmd_index; // here_doc LIMITER cmd1 cmd2 ... outfile
	else
		cmd_arg_index = 2 + cmd_index; // infile cmd1 cmd2 ... outfile
	execute_cmd(data->argv[cmd_arg_index], data->envp, data);
	exit(127);
}

int	wait_for_children(t_pipex *data)
{
	int	exit_code;
	int	status;
	int	i;

	i = 0;
	exit_code = 0;
	while (i < data->cmd_count)
	{
		waitpid(data->pids[i], &status, 0);
		if (WIFEXITED(status))
			exit_code = WEXITSTATUS(status);
		else
			exit_code = 1;
		i++;
	}
	return (exit_code);
}

void	close_parent_fds(t_pipex *data)
{
	int i;

	i = 0;
	while (i < (data->cmd_count - 1))
	{
		if (data->pipes[i][0] >= 0)
			close(data->pipes[i][0]);
		if (data->pipes[i][1] >= 0)
			close(data->pipes[i][1]);
		data->pipes[i][0] = -1;
		data->pipes[i][1] = -1;
		i++;
	}
	if (data->fd_in >= 0)
	{
		close(data->fd_in);
		data->fd_in = -1;
	}
	if (data->fd_out >= 0)
	{
		close(data->fd_out);
		data->fd_out = -1;
	}
}