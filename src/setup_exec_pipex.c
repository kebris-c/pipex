/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setup_exec_pipex.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kebris-c <kebris-c@student.42madrid.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 17:55:37 by kebris-c          #+#    #+#             */
/*   Updated: 2025/10/13 13:35:29 by kebris-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static void	ft_close_all_fds(t_cmd *pipx, t_struct var)
{
	t_cmd	*curr;

	if (!pipx)
		return ;
	curr = pipx;
	while (curr)
	{
		if (curr->fd[0] != STDIN_FILENO && curr->fd[0] != var.infile_fd)
			close(curr->fd[0]);
		if (curr->fd[1] != STDOUT_FILENO && curr->fd[1] != var.outfile_fd)
			close(curr->fd[1]);
		curr = curr->next;
	}
}

static int	exec_pipex_aux(t_struct var, t_cmd **curr, t_cmd *pipx, char **envp)
{
	while (*curr)
	{
		(*curr)->pid = fork();
		if ((*curr)->pid == -1)
			return (perror("fork"), -1);
		if ((*curr)->pid == 0)
		{
			if ((dup2((*curr)->fd[0], STDIN_FILENO) == -1) \
					|| (dup2((*curr)->fd[1], STDOUT_FILENO) == -1))
			{
				perror("dup2");
				_exit(EXIT_FAILURE);
			}
			ft_close_all_fds(pipx, var);
			execve((*curr)->path, (*curr)->cmd, envp);
			perror("execve");
			_exit(127);
		}
		if ((*curr)->fd[0] != STDIN_FILENO)
			close((*curr)->fd[0]);
		if ((*curr)->fd[1] != STDOUT_FILENO)
			close((*curr)->fd[1]);
		*curr = (*curr)->next;
	}
	return (EXIT_SUCCESS);
}

int	exec_pipex(t_struct var, t_cmd *pipx, char **envp)
{
	t_cmd	*curr;
	int		status;

	if (!pipx || !envp)
		return (EXIT_FAILURE);
	curr = pipx;
	if (exec_pipex_aux(var, &curr, pipx, envp) == -1)
		return (-1);
	status = 0;
	curr = pipx;
	while (curr)
	{
		waitpid(curr->pid, &status, 0);
		curr = curr->next;
	}
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (EXIT_SUCCESS);
}

int	setup_pipex(t_cmd **pipx, t_struct *var)
{
	t_cmd	*curr;
	int		fd[2];

	if (!pipx || !*pipx)
		return (-1);
	curr = *pipx;
	curr->fd[0] = var->infile_fd;
	while (curr && curr->next)
	{
		if (pipe(fd) == -1)
			return (perror("pipe"), free_all(var, pipx, NULL, NULL), -1);
		curr->fd[1] = fd[1];
		curr->next->fd[0] = fd[0];
		curr = curr->next;
	}
	curr->fd[1] = var->outfile_fd;
	return (0);
}
