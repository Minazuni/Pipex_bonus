/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setup.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ko-mahon <ko-mahon@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 10:44:57 by ko-mahon          #+#    #+#             */
/*   Updated: 2025/09/10 12:05:12 by ko-mahon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	setup_first_child(t_pipex *data)
{
	int	null_fd;

	// Pour here_doc, fd_in contient déjà le pipe avec les données
	if (data->fd_in >= 0)
		dup2(data->fd_in, STDIN_FILENO);
	else
	{
		null_fd = open("/dev/null", O_RDONLY);
		dup2(null_fd, STDIN_FILENO);
		close(null_fd);
	}
	dup2(data->pipes[0][1], STDOUT_FILENO);
	close_unused_pipes(data, 0);
	// Fermer fd_in après dup2
	if (data->fd_in >= 0)
		close(data->fd_in);
}

void	setup_middle_child(t_pipex *data, int cmd_index)
{
	int	null_fd;

	if (data->pipes[cmd_index - 1][0] >= 0)
		dup2(data->pipes[cmd_index - 1][0], STDIN_FILENO);
	else
	{
		null_fd = open("/dev/null", O_RDONLY);
		dup2(null_fd, STDIN_FILENO);
		close(null_fd);
	}
	dup2(data->pipes[cmd_index][1], STDOUT_FILENO);
	close_unused_pipes(data, cmd_index);
}

void	setup_last_child(t_pipex *data)
{
	int null_fd;

	if (data->pipes[data->cmd_count - 2][0] >= 0)
		dup2(data->pipes[data->cmd_count - 2][0], STDIN_FILENO);
	else
	{
		null_fd = open("/dev/null", O_RDONLY);
		dup2(null_fd, STDIN_FILENO);
		close(null_fd);
	}
	if (data->fd_out >= 0)
		dup2(data->fd_out, STDOUT_FILENO);
	else
	{
		null_fd = open("/dev/null", O_WRONLY);
		dup2(null_fd, STDOUT_FILENO);
		close(null_fd);
	}
	close_unused_pipes(data, data->cmd_count - 1);
}