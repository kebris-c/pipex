/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kebris-c <kebris-c@student.42madrid.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 17:48:09 by kebris-c          #+#    #+#             */
/*   Updated: 2025/10/13 14:34:34 by kebris-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus/include/pipex_bonus.h"

static char	**filter_path(char **envp)
{
	char	*path_line;
	char	**paths;
	int		i;

	if (!envp)
		return (NULL);
	path_line = NULL;
	i = 0;
	while (envp[i])
	{
		if (ft_strncmp(envp[i], "PATH=", 5) == 0)
			path_line = envp[i] + 5;
		i++;
	}
	if (!path_line)
		return (NULL);
	paths = ft_split(path_line, ':');
	if (!paths)
		return (NULL);
	i = 0;
	while (paths[i])
		i++;
	return (paths);
}

static void	w_here_doc(int fd, char *del)
{
	char	*line;

	line = NULL;
	while (1)
	{
		line = get_next_line(0);
		if (!line)
			break ;
		if (ft_strncmp(line, del, ft_strlen(del)) == 0 && \
				(line[ft_strlen(del)] == '\n' || line[ft_strlen(del)] == '\0'))
		{
			free(line);
			break ;
		}
		write(fd, line, ft_strlen(line));
		free(line);
	}
	close(fd);
}

static int	pipex_aux_2(t_struct *var, int ac, char **av)
{
	int		herefd[2];

	if (var->here_doc == TRUE)
	{
		if (ac < (MIN_ARGS - 2))
			return (ft_putstr_fd("Error\nBad args", 2), EXIT_FAILURE);
		var->del = av[2];
		if (pipe(herefd) == -1)
			return (perror ("pipe here_doc"), EXIT_FAILURE);
		w_here_doc(herefd[1], var->del);
		close(herefd[1]);
		var->infile_fd = herefd[0];
		var->outfile_fd = open(av[ac - 1], O_WRONLY | O_CREAT | O_APPEND, 0644);
	}
	else
	{
		var->infile_fd = open(av[1], O_RDONLY);
		var->outfile_fd = open(av[ac - 1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	}
	return (check_fds(var));
}

static int	pipex_aux(t_struct *var, int argc, char **argv, char **envp)
{
	int	i;
	int	j;

	if (pipex_aux_2(var, argc, argv) == EXIT_FAILURE)
		return (EXIT_FAILURE);
	var->cmds = ft_calloc((size_t)var->cmds_len + 1, sizeof(*var->cmds));
	if (!var->cmds)
		return (perror("ft_calloc"), EXIT_FAILURE);
	i = 0;
	if (var->here_doc == TRUE)
		j = i + 3;
	else
		j = i + 2;
	while (i < var->cmds_len)
	{
		var->cmds[i] = ft_strdup(argv[j++]);
		if (!var->cmds[i])
		{
			var->cmds[i] = NULL;
			return (ft_free_matrix(var->cmds), perror("ft_strdup"), 1);
		}
		i++;
	}
	var->paths = filter_path(envp);
	return (EXIT_SUCCESS);
}

int	main(int argc, char **argv, char **envp)
{
	t_struct	var;

	ft_bzero(&var, sizeof(var));
	var.infile_fd = -1;
	var.outfile_fd = -1;
	var.cmds_len = argc - 3;
	if (ft_strncmp(argv[1], "here_doc", 8) == 0)
	{
		var.here_doc = TRUE;
		var.cmds_len -= 1;
		if (argc < MIN_ARGS + 2)
			return (ft_putstr_fd("Error\nBad args", 2), EXIT_FAILURE);
	}
	if (argc < MIN_ARGS)
		return (ft_putstr_fd("Error\nBad args", 2), EXIT_FAILURE);
	if (pipex_aux(&var, argc, argv, envp) == EXIT_FAILURE)
		return (close_all_fds(&var), EXIT_FAILURE);
	var.pipx = build_pipex(var.cmds, var.paths, var.cmds_len);
	if (!var.pipx)
		return (free_all(&var, NULL, var.cmds, var.paths), EXIT_FAILURE);
	if (setup_pipex(&var.pipx, &var) == -1)
		return (free_all(&var, &var.pipx, var.cmds, var.paths), EXIT_FAILURE);
	if (exec_pipex(var.pipx, envp) == -1)
		return (free_all(&var, &var.pipx, var.cmds, var.paths), EXIT_FAILURE);
	return (free_all(&var, &var.pipx, var.cmds, var.paths), EXIT_SUCCESS);
}
