#include <pthread.h>
#include <stdio.h>
#include <unistd.h>


// Crear un thread y ejecutar una función

// void *routine(void *arg)
// {
//     (void)arg;
//     printf("Hello from the thread!\n");
//     return (NULL);
// }

// int main(void)
// {
//     pthread_t thread;

//     pthread_create(&thread, NULL, routine, NULL);
//     pthread_join(thread, NULL);
//     return (0);
// }

// -----------------------------------------------------------// 

//Crear dos threads y observar su orden de ejecución.

// void *routine(void *arg)
// {
// 	int a;

// 	a = *(int *)arg;
//     printf("Hello from the thread %d!\n", a);
//     return (NULL);
// }

// int main(void)
// {
//     pthread_t thread;
// 	pthread_t thread2;
// 	int	id;
// 	int	id2;

// 	id = 1;
// 	id2 = 2;
// 	pthread_create(&thread, NULL, routine, &id);
// 	pthread_create(&thread2, NULL, routine, &id2);
// 	pthread_join(thread, NULL);
// 	pthread_join(thread2, NULL);
//     return (0);
// }

// -----------------------------------------------------------// 
// Modificar una variable compartida desde dos threads.

// void *routine(void *arg)
// {
// 	int *a;
// 	int i;

// 	a = (int *)arg;
// 	i = 0;
// 	while (i < 100000)
// 	{
// 		(*a)++;
// 		i++;
// 	}
//     return (NULL);
// }

// int main(void)
// {
//     pthread_t thread;
// 	pthread_t thread2;
// 	int	counter;

// 	counter = 0;
// 	pthread_create(&thread, NULL, routine, &counter);
// 	pthread_create(&thread2, NULL, routine, &counter);
// 	pthread_join(thread, NULL);
// 	pthread_join(thread2, NULL);
// 	printf("%d\n", counter);
//     return (0);
// }

// -----------------------------------------------------------// 

// Proteger esa variable mediante un mutex.

// typedef struct s_data
// {
// 	int counter;
// 	pthread_mutex_t mutex;
// }				t_data;

// void *routine(void *arg)
// {
// 	t_data *a;
// 	int i;
	
// 	a = (t_data *)arg;
// 	i = 0;
// 	while (i < 100000)
// 	{
// 		pthread_mutex_lock(&a->mutex);
// 		a->counter++;
// 		pthread_mutex_unlock(&a->mutex);
// 		i++;
// 	}
//     return (NULL);
// }

// int main(void)
// {
// 	t_data structure;
//     pthread_t thread;
// 	pthread_t thread2;
// 	pthread_mutex_init(&structure.mutex, NULL);

// 	structure.counter = 0;
// 	pthread_create(&thread, NULL, routine, &structure);
// 	pthread_create(&thread2, NULL, routine, &structure);
// 	pthread_join(thread, NULL);
// 	pthread_join(thread2, NULL);
// 	printf("%d\n", structure.counter);
// 	pthread_mutex_destroy(&structure.mutex);
//     return (0);
// }

// -----------------------------------------------------------// 

// Dormir un thread y despertarlo mediante una condition variable.

typedef struct s_data
{
	int 			ready;
	pthread_mutex_t mutex;
	pthread_cond_t	cond;
}				t_data;

void *routine1(void *arg)
{
	t_data *a;
	
	a = (t_data *)arg;
	pthread_mutex_lock(&a->mutex);
	while (a->ready != 1)
	{
		printf("Thread 1 is sleeping\n");
		pthread_cond_wait(&a->cond, &a->mutex);
	}
	printf("Thread 1 is awake!!!!\n");
	pthread_mutex_unlock(&a->mutex);
    return (NULL);
}
void *routine2(void *arg)
{
	t_data *a;
	
	a = (t_data *)arg;
	sleep(3);
	pthread_mutex_lock(&a->mutex);
	a->ready = 1;
	pthread_cond_signal(&a->cond);
	pthread_mutex_unlock(&a->mutex);
	return (NULL);
}

int main(void)
{
	t_data structure;
    pthread_t thread;
	pthread_t thread2;
	pthread_mutex_init(&structure.mutex, NULL);
	pthread_cond_init(&structure.cond, NULL);

	structure.ready = 0;
	pthread_create(&thread, NULL, routine1, &structure);
	pthread_create(&thread2, NULL, routine2, &structure);
	pthread_join(thread, NULL);
	pthread_join(thread2, NULL);
	pthread_mutex_destroy(&structure.mutex);
	pthread_cond_destroy(&structure.cond);
    return (0);
}
