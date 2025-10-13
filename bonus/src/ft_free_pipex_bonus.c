/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_free_pipex_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kebris-c <kebris-c@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 16:01:35 by kebris-c          #+#    #+#             */
/*   Updated: 2025/10/13 13:18:59 by kebris-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus/include/pipex_bonus.h"

void	close_all_fds(t_struct *var)
{
	t_cmd	*curr;

	if (!var)
		return ;
	if (var->infile_fd >= 0 && var->infile_fd != STDIN_FILENO)
		close(var->infile_fd);
	if (var->outfile_fd >= 0 && var->outfile_fd != STDOUT_FILENO)
		close(var->outfile_fd);
	curr = var->pipx;
	while (curr)
	{
		if (curr->fd[0] >= 0 && curr->fd[0] != STDIN_FILENO)
			close(curr->fd[0]);
		if (curr->fd[1] >= 0 && curr->fd[1] != STDOUT_FILENO)
			close(curr->fd[1]);
		curr = curr->next;
	}
}

static void	ft_strjoin_free_aux(char **str, char *s1, char *s2)
{
	int	i;
	int	j;

	i = 0;
	while (s1[i])
	{
		(*str)[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2[j])
	{
		(*str)[i] = s2[j];
		i++;
		j++;
	}
	(*str)[i] = '\0';
}

char	*ft_strjoin_free(char *s1, char *s2, int flag)
{
	char	*str;
	size_t	total_len;

	if ((!s1 && !s2) || !flag || flag < 1 || flag > 3)
		return (NULL);
	else if (!s1)
		return (ft_strdup(s2));
	else if (!s2)
		return (ft_strdup(s1));
	total_len = ft_strlen(s1) + ft_strlen(s2) + 1;
	str = (char *)malloc(sizeof(char) * (total_len));
	if (!str)
		return (NULL);
	ft_strjoin_free_aux(&str, s1, s2);
	if (flag == 1)
		return (free(s1), str);
	else if (flag == 2)
		return (free(s2), str);
	return (free(s1), free(s2), str);
}

void	free_all(t_struct *var, t_cmd **pipe, char **cmds, char **paths)
{
	if (pipe)
		ft_cmdclear(pipe, free);
	if (cmds)
		ft_free_matrix(cmds);
	if (paths)
		ft_free_matrix(paths);
	close_all_fds(var);
}

void	ft_cmdclear(t_cmd **head, void (*del)(void *))
{
	t_cmd	*next;

	if (!head || !del)
		return ;
	while (*head)
	{
		next = (*head)->next;
		ft_free_matrix((*head)->cmd);
		del((*head)->path);
		del(*head);
		*head = next;
	}
	*head = NULL;
}
