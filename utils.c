/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ko-mahon <ko-mahon@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 10:00:00 by ko-mahon          #+#    #+#             */
/*   Updated: 2025/09/10 12:05:26 by ko-mahon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	free_str_array(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

void	here_doc_input(char *limiter, int pipe_fd[2])
{
	char	*line;
	size_t	limiter_len;

	close(pipe_fd[0]); // ferme le côté lecture
	limiter_len = ft_strlen(limiter);
	write(STDOUT_FILENO, "heredoc> ", 9); // prompt pour l'utilisateur
	while (1)
	{
		line = get_next_line(STDIN_FILENO);
		if (!line) // EOF (Ctrl+D)
			break ;
		// Enlever le '\n' de la fin pour comparer correctement
		if (line[ft_strlen(line) - 1] == '\n')
			line[ft_strlen(line) - 1] = '\0';
		// Comparer avec le limiteur
		if (ft_strncmp(line, limiter, limiter_len) == 0
			&& ft_strlen(line) == limiter_len)
		{
			free(line);
			break ;
		}
		// Remettre le '\n' et écrire dans le pipe
		line[ft_strlen(line)] = '\n';
		write(pipe_fd[1], line, ft_strlen(line));
		free(line);
		write(STDOUT_FILENO, "heredoc> ", 9); // prompt suivant
	}
	close(pipe_fd[1]);
}

void	close_unused_pipes(t_pipex *data, int cmd_index)
{
	int	i;

	i = 0;
	while (i < data->cmd_count - 1)
	{
		if (i != cmd_index - 1)
			close(data->pipes[i][0]);
		if (i != cmd_index)
			close(data->pipes[i][1]);
		i++;
	}
}

void	free_pipes_on_error(int **pipes, int count)
{
	int i;

	i = 0;
	while (i < count)
	{
		free(pipes[i]);
		i++;
	}
	free(pipes);
}