/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   priority.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsalinas <fsalinas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 15:51:17 by fsalinas          #+#    #+#             */
/*   Updated: 2026/12/04 23:43:52 by fsalinas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int ft_priority(t_coder *a, t_coder *b)
{
	
	if (!ft_strcmp(a->exec->config.scheduler, "edf"))
	{
		if (a->deadline < b->deadline)
			return (1);
		else if (a->deadline > b->deadline)
			return(0);
	}
	if (a->arrival_order < b->arrival_order)
		return(1);
	else
		return (0);
}