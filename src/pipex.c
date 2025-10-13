/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kebris-c <kebris-c@student.42madrid.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 17:48:09 by kebris-c          #+#    #+#             */
/*   Updated: 2025/10/13 14:29:40 by kebris-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static int	filter_path(t_struct *var, char **envp)
{
	char	*path_line;
	int		i;

	if (!envp)
		return (EXIT_FAILURE);
	path_line = NULL;
	i = 0;
	while (envp[i])
	{
		if (ft_strncmp(envp[i], "PATH=", 5) == 0)
			path_line = envp[i] + 5;
		i++;
	}
	if (!path_line)
		return (EXIT_FAILURE);
	var->paths = ft_split(path_line, ':');
	if (!var->paths)
		return (perror("ft_split"), EXIT_FAILURE);
	return (EXIT_SUCCESS);
}

static int	pipex_aux2(t_struct *var, char **argv)
{
	int	i;
	int	j;

	i = 0;
	j = i + 2;
	while (i < var->cmds_len)
	{
		var->cmds[i] = ft_strdup(argv[j++]);
		if (!var->cmds[i++])
		{
			var->cmds[i - 1] = NULL;
			ft_free_matrix(var->cmds);
			perror("ft_strdup");
			return (EXIT_FAILURE);
		}
	}
	return (EXIT_SUCCESS);
}

static int	pipex_aux(t_struct *var, int argc, char **argv, char **envp)
{
	var->infile_fd = open(argv[1], O_RDONLY);
	if (var->infile_fd < 0)
	{
		perror("infile_fd");
		var->infile_fd = open("/dev/null", O_RDONLY);
	}
	var->outfile_fd = open(argv[argc - 1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (var->outfile_fd < 0)
	{
		perror("outfile_fd");
		var->outfile_fd = open("/dev/null", O_RDONLY);
	}
	var->cmds = ft_calloc((size_t)var->cmds_len + 1, sizeof(*var->cmds));
	if (!var->cmds)
		return (perror("ft_calloc"), EXIT_FAILURE);
	if (pipex_aux2(var, argv) == EXIT_FAILURE)
		return (EXIT_FAILURE);
	return (filter_path(var, envp));
}

int	main(int argc, char **argv, char **envp)
{
	t_struct	var;

	if (argc != 5)
		return (ft_putstr_fd("Error\nBad arguments\n", 2), EXIT_FAILURE);
	var.infile_fd = -1;
	var.outfile_fd = -1;
	var.pipx = NULL;
	var.paths = NULL;
	var.cmds = NULL;
	var.status = 0;
	var.cmds_len = 0;
	var.cmds_len = argc - 3;
	if (pipex_aux(&var, argc, argv, envp) == EXIT_FAILURE)
		return (close_all_fds(&var), EXIT_FAILURE);
	var.pipx = build_pipex(var.cmds, var.paths, var.cmds_len);
	if (!var.pipx)
		return (free_all(&var, NULL, var.cmds, var.paths), EXIT_FAILURE);
	if (setup_pipex(&var.pipx, &var) == -1)
		return (free_all(&var, &var.pipx, var.cmds, var.paths), EXIT_FAILURE);
	var.status = exec_pipex(var, var.pipx, envp);
	if (var.status == -1)
		return (free_all(&var, &var.pipx, var.cmds, var.paths), EXIT_FAILURE);
	return (free_all(&var, &var.pipx, var.cmds, var.paths), var.status);
}
