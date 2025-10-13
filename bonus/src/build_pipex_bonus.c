/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_pipex_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kebris-c <kebris-c@student.42madrid.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/22 18:13:15 by kebris-c          #+#    #+#             */
/*   Updated: 2025/10/13 14:38:02 by kebris-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus/include/pipex_bonus.h"

static char	*resolve_path(char *cmd, char **paths)
{
	char	*supposed;
	char	*tmp;
	int		i;

	if (!cmd || !paths)
		return (NULL);
	supposed = ft_strdup(cmd);
	if (!supposed)
		return (NULL);
	if (access(supposed, X_OK) == 0)
		return (supposed);
	free(supposed);
	i = 0;
	while (paths[i] != NULL)
	{
		tmp = ft_strjoin(paths[i++], "/");
		supposed = ft_strjoin(tmp, cmd);
		free(tmp);
		if (!supposed)
			return (NULL);
		if (access(supposed, X_OK) == 0)
			return (supposed);
		free(supposed);
	}
	return (NULL);
}

static t_cmd	*ft_cmdnew(char *cmd, char **paths)
{
	t_cmd	*new;

	if (!cmd || !paths)
		return (NULL);
	new = malloc(sizeof(*new));
	if (!new)
		return (NULL);
	new->cmd = ft_split(cmd, ' ');
	if (!new->cmd)
		return (free(new), NULL);
	new->path = resolve_path(new->cmd[0], paths);
	if (!new->path)
		return (ft_free_matrix(new->cmd), free(new), NULL);
	new->next = NULL;
	new->fd[0] = -1;
	new->fd[1] = -1;
	new->pid = -1;
	return (new);
}

t_cmd	*build_pipex(char **cmds, char **paths, int cmds_len)
{
	t_cmd	*head;
	t_cmd	*new_node;
	t_cmd	*curr;
	int		i;

	head = ft_cmdnew(cmds[0], paths);
	if (!head)
		return (NULL);
	curr = head;
	i = 1;
	while (i < cmds_len)
	{
		new_node = ft_cmdnew(cmds[i], paths);
		if (!new_node)
			return (ft_cmdclear(&head, free), NULL);
		curr->next = new_node;
		curr = curr->next;
		i++;
	}
	return (head);
}
