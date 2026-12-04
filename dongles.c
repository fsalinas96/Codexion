/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsalinas <fsalinas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 20:40:23 by fsalinas          #+#    #+#             */
/*   Updated: 2026/12/04 22:32:01 by fsalinas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	take_dongles(t_coder *coder)
{
	int d1;
	int d2;
	long	cd_dongle;
	t_dongles	*dongles;
	t_time	alarm;
	
	dongles = coder->exec->dongles;
	d1 = coder->dongle1;
	d2 = coder->dongle2;
	pthread_mutex_lock(&coder->exec->mutex);
	while (dongles[d1].in_use || dongles[d2].in_use 
		|| dongles[d1].available_at > get_time() 
		|| dongles[d2].available_at > get_time())
	{
		if (dongles[d1].in_use || dongles[d2].in_use)
			pthread_cond_wait(&coder->exec->cond_var, &coder->exec->mutex);
		else
		{
			if (dongles[d1].available_at > dongles[d2].available_at)
				cd_dongle = dongles[d1].available_at;
			else
				cd_dongle = dongles[d2].available_at;
			alarm = time_conv(cd_dongle);
			pthread_cond_timedwait(&coder->exec->cond_var, &coder->exec->mutex, &alarm);
		}
	}
	dongles[d1].in_use = 1;
	dongles[d2].in_use = 1;
	pthread_mutex_unlock(&coder->exec->mutex);
	return(1);
}

void	release_dongles(t_coder *coder)
{
	int d1;
	int d2;
	
	d1 = coder->dongle1;
	d2 = coder->dongle2;
	pthread_mutex_lock(&coder->exec->mutex);
	coder->exec->dongles[d1].in_use = 0;
	coder->exec->dongles[d1].available_at = get_time() + coder->exec->config.dongle_cd;
	coder->exec->dongles[d2].in_use = 0;
	coder->exec->dongles[d2].available_at = coder->exec->dongles[d1].available_at;
	pthread_cond_broadcast(&coder->exec->cond_var);
	pthread_mutex_unlock(&coder->exec->mutex);
}

t_time time_conv(long time)
{
	t_time ts;		

	ts.tv_sec = time/1000;
	ts.tv_nsec = (time%1000) * 1000000;
	return (ts);
}