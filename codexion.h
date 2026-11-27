/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsalinas <fsalinas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:14:32 by fsalinas          #+#    #+#             */
/*   Updated: 2026/11/27 19:30:34 by fsalinas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

typedef struct	s_config
{
	int n_coders;
	int t_burnout;
	int t_compile;
	int t_debug;
	int t_refactor;
	int compiles_req;
	int dongle_cd;
	char *scheduler;
}	t_config;

typedef struct s_coder
{
	int	id;
	int deadline;
	int	n_compiles;
}	t_coder;

typedef struct s_dongles
{
	int	id;
}	t_dongles;
// number_of_coders 
// time_to_burnout 
// time_to_compile 
// time_to_debug
// time_to_refactor 
// number_of_compiles_required 
// dongle_cooldown 
// scheduler


int	ft_atoi(const char *nptr);
int parser(int argc, char **argv, t_config *args);
int	ft_strcmp(char *s1, char *s2);
