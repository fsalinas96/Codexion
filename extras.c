/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extras.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsalinas <fsalinas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:34:39 by fsalinas          #+#    #+#             */
/*   Updated: 2026/11/30 21:20:07 by fsalinas         ###   ########.fr       */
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

int	main(void)
{
	printf("%d\n", ft_atoi("zzzzz"));
}