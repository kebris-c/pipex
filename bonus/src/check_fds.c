/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_fds.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kebris-c <kebris-c@student.42madrid.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 14:35:14 by kebris-c          #+#    #+#             */
/*   Updated: 2025/10/13 14:36:34 by kebris-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus/include/pipex_bonus.h"

int	check_fds(t_struct *var)
{
	if (var->infile_fd < 0)
	{
		perror("infile_fd");
		var->infile_fd = open("/dev/null", O_RDONLY);
	}
	if (var->outfile_fd < 0)
	{
		perror("outfile_fd");
		var->outfile_fd = open("/dev/null", O_RDONLY);
	}
	return (EXIT_SUCCESS);
}
