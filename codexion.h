/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsalinas <fsalinas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:14:32 by fsalinas          #+#    #+#             */
/*   Updated: 2026/12/04 23:43:58 by fsalinas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/time.h>
#include <time.h>

typedef struct s_exec t_exec;
typedef struct s_coder t_coder;

typedef struct	s_config
{
	int n_coders;
	int t_burnout;
	int t_compile;
	int t_debug;
	int t_refactor;
	int compiles_req;
	long dongle_cd;
	char *scheduler;
}	t_config;

typedef struct s_coder
{
	int				id;
	int				dongle1;
	int				dongle2;
	long 			deadline;
	int				n_compiles;
	pthread_t		thread;
	t_exec			*exec;
	int				arrival_order;
}	t_coder;

typedef struct s_dongles
{
	int		id;
	int		in_use;
	long	available_at;
}	t_dongles;

typedef struct s_scheduler
{
	int			queue;
	int			max_queue;
	int			next_order;
	t_coder		**coder_in_q;
}			t_scheduler;

typedef struct s_exec
{
	int				stop;
	long			start_time;
	pthread_mutex_t	mutex;
	pthread_cond_t	cond_var;
	t_coder			*coder;
	t_config		config;
	t_dongles		*dongles;
	t_scheduler		scheduler;
	pthread_t		monitor;
}	t_exec;

typedef struct timespec t_time;

// CODEXION
int	join_thread(t_exec *exec);
int	main(int argc, char **argv);

// DONGLES
int	take_dongles(t_coder *coder);
void	release_dongles(t_coder *coder);

// EXTRAS
void	ft_clean(t_exec *exec);
long	get_time(void);
t_coder *heap_peek(t_scheduler *scheduler);

// HEAP
void heap_swap(t_scheduler *scheduler, int i, int j);
void sift_up(t_scheduler *scheduler, int i);
void sift_down(t_scheduler *scheduler, int i);
int heap_push(t_scheduler *scheduler, t_coder *coder);
t_coder *heap_pop(t_scheduler *scheduler);


// INITS
int init_coders(t_exec *exec);
int	init_dongles(t_exec *exec);
int init_scheduler(t_exec *exec);
int init_exec(t_exec *exec);
int init_threads(t_exec *exec);

// PARSER
int	ft_atoi(const char *nptr);
int	ft_strcmp(char *s1, char *s2);
int	is_number(char *str);
int	is_valid_input(t_config *args);
int parser(int argc, char **argv, t_config *args);

// PRIORITY
int ft_priority(t_coder *a, t_coder *b);