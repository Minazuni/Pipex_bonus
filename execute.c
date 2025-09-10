/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ko-mahon <ko-mahon@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 10:00:00 by ko-mahon          #+#    #+#             */
/*   Updated: 2025/09/10 10:56:41 by ko-mahon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	execute_cmd(char *cmd, char **envp, t_pipex *data)
{
	char	**cmd_args;
	char	*cmd_path;

	cmd_args = ft_split(cmd, ' ');
	if (!cmd_args || !cmd_args[0])
	{
		write(2, "command not found\n", 18);
		free_str_array(cmd_args);
		cleanup_pipex(data); // <<<<< AJOUT
		exit(127);
	}
	if (ft_strchr(cmd_args[0], '/'))
	{
		if (access(cmd_args[0], X_OK) == 0)
			execve(cmd_args[0], cmd_args, envp);
		write(2, "command not found\n", 18);
		free_str_array(cmd_args);
		cleanup_pipex(data); // <<<<< AJOUT
		exit(127);
	}
	cmd_path = get_cmd_path(cmd_args[0], envp);
	if (cmd_path && access(cmd_path, X_OK) == 0)
		execve(cmd_path, cmd_args, envp);
	write(2, "command not found\n", 18);
	free(cmd_path);
	free_str_array(cmd_args);
	cleanup_pipex(data); // <<<<< AJOUT
	exit(127);
}

char	*get_cmd_path(char *cmd, char **envp)
{
	char	**paths;
	char	*path_env;
	char	*full_path;
	char	*tmp;
	int		i;

	path_env = get_path_env(envp);
	if (!path_env)
		return (NULL);
	paths = ft_split(path_env, ':');
	if (!paths)
		return (NULL);
	i = 0;
	while (paths[i])
	{
		tmp = ft_strjoin(paths[i], "/");
		if (!tmp)
		{
			free_str_array(paths);
			return (NULL);
		}
		full_path = ft_strjoin_free(tmp, cmd);
		if (!full_path)
		{
			free_str_array(paths);
			return (NULL);
		}
		if (access(full_path, X_OK) == 0)
		{
			free_str_array(paths);
			return (full_path);
		}
		free(full_path);
		i++;
	}
	free_str_array(paths);
	return (NULL);
}

char	*get_path_env(char **envp)
{
	int i;

	if (!envp)
		return (NULL);

	i = 0;
	while (envp[i])
	{
		if (ft_strncmp(envp[i], "PATH=", 5) == 0)
			return (envp[i] + 5);
		i++;
	}
	return (NULL);
}