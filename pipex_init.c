/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ko-mahon <ko-mahon@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 10:00:00 by ko-mahon          #+#    #+#             */
/*   Updated: 2025/09/10 12:04:22 by ko-mahon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	init_pipex(t_pipex *data, char **argv, char **envp, int argc)
{
	data->fd_in = -1;
	data->fd_out = -1;
	data->pipes = NULL;
	data->pids = NULL;
	data->cmd_count = 0;
	data->here_doc = 0;
	data->argv = argv;
	data->envp = envp;
	data->argc = argc;
	data->outfile_error = 0;
}

int	setup_files(t_pipex *data)
{
	int	tmp_fd[2];

	if (data->here_doc)
	{
		if (pipe(tmp_fd) == -1)
		{
			perror("pipe");
			return (0);
		}
		// Le limiteur est argv[2] en mode here_doc
		here_doc_input(data->argv[2], tmp_fd);
		data->fd_in = tmp_fd[0];
		// Le fichier de sortie est le dernier argument
		data->fd_out = open(data->argv[data->argc - 1],
				O_CREAT | O_WRONLY | O_APPEND, 0644);
	}
	else
	{
		data->fd_in = open_input_file(data->argv[1]);
		data->fd_out = open_output_file(data->argv[data->argc - 1], 0);
	}
	if (data->fd_out < 0)
		data->outfile_error = 1;
	return (1);
}

int	create_pipes(t_pipex *data)
{
	int	i;
	int	j;

	data->pipes = malloc(sizeof(int *) * (data->cmd_count - 1));
	data->pids = malloc(sizeof(pid_t) * data->cmd_count);
	if (!data->pipes || !data->pids)
		return (0);
	i = 0;
	while (i < data->cmd_count - 1)
	{
		data->pipes[i] = malloc(sizeof(int) * 2);
		if (!data->pipes[i] || pipe(data->pipes[i]) == -1)
		{
			// cleanup partiel si erreur
			j = 0;
			while (j <= i)
			{
				if (data->pipes[j])
					free(data->pipes[j]);
				j++;
			}
			free(data->pipes);
			data->pipes = NULL;
			free(data->pids);
			data->pids = NULL;
			return (0);
		}
		i++;
	}
	return (1);
}

void	cleanup_pipes(t_pipex *data)
{
	int	i;

	if (!data || !data->pipes)
		return ;
	i = 0;
	while (i < data->cmd_count - 1)
	{
		if (data->pipes[i])
		{
			if (data->pipes[i][0] >= 0)
				close(data->pipes[i][0]);
			if (data->pipes[i][1] >= 0)
				close(data->pipes[i][1]);
			free(data->pipes[i]);
		}
		i++;
	}
	free(data->pipes);
	data->pipes = NULL;
}

void	cleanup_pipex(t_pipex *data)
{
	cleanup_pipes(data);
	if (data->fd_in >= 0)
		close(data->fd_in);
	if (data->fd_out >= 0)
		close(data->fd_out);
	if (data->pids)
	{
		free(data->pids);
		data->pids = NULL;
	}
}