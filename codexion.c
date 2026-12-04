/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsalinas <fsalinas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 19:57:34 by fsalinas          #+#    #+#             */
/*   Updated: 2026/12/04 17:30:54 by fsalinas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

//each coder must be represented by a thread

//To prevent coders from duplicating dongles, you must protect each dongle’s state
//with a mutex (pthread_mutex_t). A condition variable (pthread_cond_t) may be
//used to manage waiting queues

// after a coder releases a dongle, the dongle
// cannot be taken again until dongle_cooldown milliseconds have elapsed.

//when multiple coders request the same dongle, it must grant access according to scheduler.

//The burnout log must be printed within 10 ms of the actual burnout time

//Logging must be serialized so that two messages never interleave on a single line (use a mutex to protect output).

//You must implement a priority queue (heap) for FIFO/EDF scheduling (no standard library priority queue may be used).

// pthread_create	Crear coders y monitor
// pthread_mutex_lock	Proteger información compartida
// pthread_mutex_unlock	Terminar una sección crítica
// pthread_cond_wait	Esperar cambios en los recursos
// pthread_cond_timedwait	Esperar cooldowns o deadlines
// pthread_cond_signal	Notificar a un thread
// pthread_cond_broadcast	Notificar a todos los threads que esperan en esa condición
// pthread_join	Esperar la terminación de los threads

// [OK] Parsing y validación de argumentos
// [OK] Definición de estructuras
// [OK] Inicialización de recursos
// [OK] Creación de threads
// [OK] Ciclo de trabajo de cada coder
// [OK] Asignación segura de dongles
// [OK] Implementación de cooldowns
// [ ] Scheduler FIFO
// [ ] Scheduler EDF
// [ ] Monitor de burnout
// [ ] Finalización y limpieza de recursos
// [ ] Testing de data races, deadlocks y leaks

// main()
//  ├── Declarar t_exec
//  ├── parser()
//  ├── init_exec()
//  ├── init_threads()
//  ├── Esperar todos los threads (pthread_join)
//  ├── Destruir condition variable
//  ├── Destruir mutex
//  └── ft_clean()

#include "codexion.h"

int	join_thread(t_exec *exec)
{
	int i;
	int	thread_error;
	int	errors;

	i = 0;
	errors = 0;
	while (i < exec->config.n_coders)
	{
		thread_error = pthread_join(exec->coder[i].thread, NULL);
		if (thread_error != 0)
			errors++;
		i++;
	}
	return(errors == 0);
}
int	main(int argc, char **argv)
{
	t_exec	exec;
	
	if (parser(argc, argv, &exec.config) == 0)
		return(1);
	if (init_exec(&exec) == 0)
		return(1);
	exec.start_time = get_time();
	if (init_threads(&exec) == 0)
	{
		pthread_cond_destroy(&exec.cond_var);
		pthread_mutex_destroy(&exec.mutex);
		ft_clean(&exec);
		return(1);
	}
	if (!join_thread(&exec))
		return(1);
	pthread_cond_destroy(&exec.cond_var);
	pthread_mutex_destroy(&exec.mutex);
	ft_clean(&exec);
	return(0);
}
