/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kebris-c <kebris-c@student.42madrid.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 17:50:39 by kebris-c          #+#    #+#             */
/*   Updated: 2025/10/13 14:34:53 by kebris-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_BONUS_H
# define PIPEX_BONUS_H

# include "libft/include/libft.h"

# define MIN_ARGS 5

typedef struct s_cmd
{
	int				fd[2];
	pid_t			pid;
	char			**cmd;
	char			*path;
	struct s_cmd	*next;
}	t_cmd;

typedef struct s_struct
{
	t_cmd	*pipx;
	char	**cmds;
	char	**paths;
	int		cmds_len;
	int		infile_fd;
	int		outfile_fd;
	char	*del;
	t_bool	here_doc;
}	t_struct;

int		pipex(int argc, char **argv, char **envp);
t_cmd	*build_pipex(char **cmds, char **paths, int cmds_len);
void	ft_cmdclear(t_cmd **head, void (*del)(void *));
char	*ft_strjoin_free(char *s1, char *s2, int flag);
void	free_all(t_struct *var, t_cmd **pipx, char **cmds, char **paths);
int		setup_pipex(t_cmd **pipx, t_struct *var);
int		exec_pipex(t_cmd *pipx, char **envp);
void	close_all_fds(t_struct *var);
int		check_fds(t_struct *var);

#endif
