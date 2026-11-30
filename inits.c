/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   inits.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsalinas <fsalinas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 15:51:47 by fsalinas          #+#    #+#             */
/*   Updated: 2026/11/30 20:24:46 by fsalinas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int init_coders(t_exec *exec)
{
    int i;

    i = 0;
    exec->coder = malloc(sizeof(t_coder) * exec->config.n_coders);
    if (!exec->coder)
        return(0);
    while (i < exec->config.n_coders)
    {
		exec->coder[i].id = i + 1;
        exec->coder[i].dongle1 = i;
        exec->coder[i].dongle2 = (i + exec->config.n_coders - 1) % exec->config.n_coders;
		exec->coder[i].n_compiles = 0;
		exec->coder[i].exec = exec;
        i++;
    }
	return (1);
}

int	init_dongles(t_exec *exec)
{
	int	i;

	i = 0;
	exec->dongles = malloc(sizeof(t_dongles) * exec->config.n_coders);
    if (!exec->dongles)
        return (0);
    while (i < exec->config.n_coders)
    {
        exec->dongles[i].id = i + 1;
        exec->dongles[i].in_use = 0;
        exec->dongles[i].available_at = 0;
        i++;
    }
    return (1);
}

int init_scheduler(t_exec *exec)
{
    exec->scheduler.queue = 0;
    exec->scheduler.max_queue = exec->config.n_coders;
    exec->scheduler.next_order = 0;
    exec->scheduler.coder_in_q = malloc(sizeof(t_coder *) * exec->config.n_coders);
    if (!exec->scheduler.coder_in_q)
        return (0);
    return (1);
}

int init_exec(t_exec *exec)
{
    exec->stop = 0;
    exec->start_time = 0;
    exec->coder = NULL;
    exec->dongles = NULL;
    exec->scheduler.coder_in_q = NULL;
    if(!init_coders(exec))
        return (0);
    if(!init_dongles(exec) || !init_scheduler(exec))
    {
        ft_clean(exec);
        return(0);
    }
    if (pthread_mutex_init(&exec->mutex, NULL) != 0)
    {
        ft_clean(exec);
        return (0);
    }
    if (pthread_cond_init(&exec->cond_var, NULL) != 0)
    {
        ft_clean(exec);
        pthread_mutex_destroy(&exec->mutex);
        return (0);
    }
   return(1); 
}

void *routine(void *arg)
{
	int a;

	a = *(int *)arg;
    printf("Thread of coder %d initialized!\n", a);
    return (NULL);
}

int init_threads(t_exec *exec)
{
    int i;

    i = 0;
    while (exec->config.n_coders > i)
    {
        pthread_create(&exec->coder[i].thread, NULL, routine, &exec->coder[i].id);
        i++;
    }
    return(1);
}

