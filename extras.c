/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extras.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsalinas <fsalinas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:34:39 by fsalinas          #+#    #+#             */
/*   Updated: 2026/12/02 18:31:25 by fsalinas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	ft_clean(t_exec *exec)
{
	free(exec->coder);
	exec->coder = NULL;
	free(exec->dongles);
	exec->dongles = NULL;
	free(exec->scheduler.coder_in_q);
	exec->scheduler.coder_in_q = NULL;
}

long	get_time(void)
{
	struct timeval	now;

	gettimeofday(&now, NULL);
	return (now.tv_sec * 1000L + now.tv_usec / 1000L);
}
t_coder *heap_peek(t_scheduler *scheduler)
{
	if (scheduler->queue == 0)
		return (NULL);
	return(scheduler->coder_in_q[0]);
}
