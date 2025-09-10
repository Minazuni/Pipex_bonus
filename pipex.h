/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ko-mahon <ko-mahon@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/04 17:41:03 by ko-mahon          #+#    #+#             */
/*   Updated: 2025/09/10 11:15:40 by ko-mahon         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include "libft/Gnl/get_next_line.h"
# include "libft/libft.h"
# include <errno.h>
# include <fcntl.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/wait.h>
# include <unistd.h>

typedef struct s_pipex
{
	int fd_in;         // fichier d'entrée
	int fd_out;        // fichier de sortie
	int **pipes;       // tableau des pipes pour chaque commande
	pid_t *pids;       // tableau des PID des enfants
	int cmd_count;     // nombre de commandes
	char **argv;       // arguments du programme
	char **envp;       // environnement
	int here_doc;      // mode here_doc actif
	int outfile_error; // erreur sur fichier de sortie
	int	argc;
}		t_pipex;

/*
** main.c
*/
int		main(int argc, char **argv, char **envp);

/*
** pipex_init.c
*/
void	init_pipex(t_pipex *data, char **argv, char **envp, int argc);
int		setup_files(t_pipex *data);
int		create_pipes(t_pipex *data);
void	cleanup_pipex(t_pipex *data);
void	cleanup_pipes(t_pipex *data);

/*
** child_process.c
*/
int		create_child_processes(t_pipex *data);
void	execute_child(t_pipex *data, int cmd_index);
int		wait_for_children(t_pipex *data);
void	close_parent_fds(t_pipex *data);

/*
** file_utils.c
*/
int		open_input_file(char *filename);
int		open_output_file(char *filename, int append);

/*
** execute.c
*/
void	execute_cmd(char *cmd, char **envp, t_pipex *data);
char	*get_cmd_path(char *cmd, char **envp);
char	*get_path_env(char **envp);

/*
** utils.c
*/
void	free_str_array(char **arr);
void	here_doc_input(char *limiter, int pipe_fd[2]);
void	close_unused_pipes(t_pipex *data, int cmd_index);
void	free_pipes_on_error(int **pipes, int count);

/*
** joinfree_utils.c
*/
char	*ft_strjoin_free(char *s1, char *s2);
size_t	ft_safe_strlen(char *s);
char	*ft_strjoin_alloc(size_t len1, size_t len2);
void	ft_strjoin_copy(char *result, char *s1, char *s2);

/*
** setup.c
*/
void	setup_first_child(t_pipex *data);
void	setup_middle_child(t_pipex *data, int cmd_index);
void	setup_last_child(t_pipex *data);

#endif
