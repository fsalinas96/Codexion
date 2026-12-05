/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsalinas <fsalinas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 23:14:07 by fsalinas          #+#    #+#             */
/*   Updated: 2026/12/05 00:16:50 by fsalinas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*Función	Responsabilidad
--heap_swap()	Intercambiar dos punteros del array.
--sift_up()	Subir un elemento hasta su posición correcta.
--sift_down()	Bajar un elemento hasta su posición correcta.
--heap_push()	Insertar un coder en la cola.
--heap_pop()	Retirar al coder con mayor prioridad.
--heap_peek()	Consultar quién tiene mayor prioridad.*/

void heap_swap(t_scheduler *scheduler, int i, int j)
{
	t_coder	*temp;

	temp = scheduler->coder_in_q[i];
	scheduler->coder_in_q[i] = scheduler->coder_in_q[j];
	scheduler->coder_in_q[j] = temp;
}

void sift_up(t_scheduler *scheduler, int i)
{
	int	father;

	father = (i - 1) / 2;
	while (i > 0 && ft_priority(scheduler->coder_in_q[i], scheduler->coder_in_q[father]))
	{
		heap_swap(scheduler, i, father);
		i = father;
		father = (i - 1) / 2;
	}
}

void sift_down(t_scheduler *scheduler, int i)
{
	int	son1;
	int	son2;
	int	prio;

	prio = i;	
	while (1)
	{
		i = prio;
		son1 = 2 * i + 1;
		son2 = 2 * i + 2;
		if (son1 < scheduler->queue && ft_priority(scheduler->coder_in_q[son1], scheduler->coder_in_q[prio]))
			prio = son1;
		if (son2 < scheduler->queue && ft_priority(scheduler->coder_in_q[son2], scheduler->coder_in_q[prio]))
			prio = son2;
		if (prio == i)
			break;
		heap_swap(scheduler, i, prio);
	}
}

int heap_push(t_scheduler *scheduler, t_coder *coder)
{
	if (scheduler->max_queue <= scheduler->queue)
		return (0);
	scheduler->coder_in_q[scheduler->queue] = coder;
	scheduler->queue++;
	sift_up(scheduler, scheduler->queue - 1);
	return(1);
}

t_coder *heap_pop(t_scheduler *scheduler)
{
	t_coder *temp;

	if (scheduler->queue == 0)
		return (NULL);
	temp = scheduler->coder_in_q[0];
	scheduler->coder_in_q[0] = scheduler->coder_in_q[scheduler->queue - 1];
	scheduler->queue--;
	if (scheduler->queue == 0 || scheduler->queue == 1)
		return (temp);
	sift_down(scheduler, 0);
	return(temp);
}
