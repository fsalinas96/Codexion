/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsalinas <fsalinas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 19:57:34 by fsalinas          #+#    #+#             */
/*   Updated: 2026/11/30 21:19:32 by fsalinas         ###   ########.fr       */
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

[OK] Parsing y validación de argumentos
[OK] Definición de estructuras
[OK] Inicialización de recursos
[ ] Creación de threads
[ ] Ciclo de trabajo de cada coder
[ ] Asignación segura de dongles
[ ] Implementación de cooldowns
[ ] Scheduler FIFO
[ ] Scheduler EDF
[ ] Monitor de burnout
[ ] Finalización y limpieza de recursos
[ ] Testing de data races, deadlocks y leaks