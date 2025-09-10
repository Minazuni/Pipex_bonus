/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ko-mahon <ko-mahon@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 10:00:00 by ko-mahon          #+#    #+#             */
/*   Updated: 2025/09/10 12:04:04 by ko-mahon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	main(int argc, char **argv, char **envp)
{
	t_pipex data;
	int exit_code;

	// Vérification des arguments pour here_doc
	if (argc < 6 && ft_strncmp(argv[1], "here_doc", 8) == 0)
	{
		write(2, "Usage: ./pipex here_doc LIMITER cmd1 ... cmdN outfile\n", 55);
		return (1);
	}
	else if (argc < 5)
	{
		write(2, "Usage: ./pipex infile cmd1 ... cmdN outfile\n", 44);
		return (1);
	}

	init_pipex(&data, argv, envp, argc);
	data.here_doc = (ft_strncmp(argv[1], "here_doc", 8) == 0);
	data.cmd_count = argc - 3 - data.here_doc;

	// ouverture fichiers
	if (!setup_files(&data))
	{
		cleanup_pipex(&data);
		return (1);
	}
	// création pipes
	if (!create_pipes(&data))
	{
		cleanup_pipex(&data);
		return (1);
	}
	// création enfants
	if (!create_child_processes(&data))
	{
		cleanup_pipex(&data);
		return (1);
	}
	close_parent_fds(&data);
	exit_code = wait_for_children(&data);
	// si outfile en erreur → code de sortie = 1
	if (data.outfile_error)
		exit_code = 1;
	cleanup_pipex(&data);
	return (exit_code);
}