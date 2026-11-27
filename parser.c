/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsalinas <fsalinas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:07:51 by fsalinas          #+#    #+#             */
/*   Updated: 2026/11/27 21:28:01 by fsalinas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// Your program must take the following arguments (all mandatory):
// number_of_coders time_to_burnout time_to_compile time_to_debug
// time_to_refactor number_of_compiles_required dongle_cooldown scheduler

// number_of_coders 
// time_to_burnout 
// time_to_compile 
// time_to_debug
// time_to_refactor 
// number_of_compiles_required 
// dongle_cooldown 
// scheduler

#include	"codexion.h"

int	ft_atoi(const char *nptr)
{
	int		i;
	long	result;

	i = 0;
	result = 0;
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		result = result * 10 + (nptr[i] - '0');
		i++;
		if (result > 2147483647)
			return(-1);
	}
	return ((int)(result));
}
int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	while ((s1[i] != '\0') || (s2[i] != '\0'))
	{
		if (s1[i] != s2[i])
			return ((unsigned char)s1[i] - (unsigned char)s2[i]);
		i++;
	}
	return (0);
}
int	is_number(char *str)
{
	int	i;

	i = 0;
	if (!str[i])
		return(0);
	while(str[i])
	{
		if(str[i] > '9' || str[i] < '0')
			return (0);
		i++;
	}
	return (1);
}
int	is_valid_input(t_config *args)
{
	if (args->n_coders < 1)
		return (0);
	if (args->t_burnout < 0)
		return (0);
	if (args->t_compile < 0)
		return (0);
	if (args->t_debug < 0)
		return (0);
	if (args->t_refactor < 0)
		return (0);
	if (args->compiles_req < 1)
		return (0);
	if (args->dongle_cd < 0)
		return (0);
	return(1);
}
int parser(int argc, char **argv, t_config *args)
{
	int	i;

	i = 1;
	if (argc != 9)
		return (0);
	if (ft_strcmp(argv[8], "edf") && ft_strcmp(argv[8], "fifo"))
		return (0);
	while (i <=7)
	{
		if (!is_number(argv[i]))
			return(0);
		i++;
	}
	args->n_coders = ft_atoi(argv[1]);
	args->t_burnout = ft_atoi(argv[2]);
	args->t_compile = ft_atoi(argv[3]);
	args->t_debug = ft_atoi(argv[4]);
	args->t_refactor = ft_atoi(argv[5]);
	args->compiles_req = ft_atoi(argv[6]);
	args->dongle_cd  = ft_atoi(argv[7]);
	args->scheduler = argv[8];
	if(!is_valid_input(args))
		return(0);
	return(1);
}
