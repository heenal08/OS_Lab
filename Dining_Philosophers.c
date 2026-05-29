#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5   // Number of philosophers

sem_t chopstick[N];

// Philosopher Function
void *philosopher(void *num)
{
    int id = *(int *)num;

    while (1)
    {
        // Thinking
        printf("Philosopher %d is THINKING\n", id);
        sleep(1);

        // Pick left chopstick
        sem_wait(&chopstick[id]);

        // Pick right chopstick
        sem_wait(&chopstick[(id + 1) % N]);

        // Eating
        printf("Philosopher %d is EATING\n", id);
        sleep(2);

        // Put down right chopstick
        sem_post(&chopstick[(id + 1) % N]);

        // Put down left chopstick
        sem_post(&chopstick[id]);

        printf("Philosopher %d finished EATING\n", id);
    }

    pthread_exit(NULL);
}

int main()
{
    pthread_t ph[N];
    int id[N];

    // Initialize semaphores
    for (int i = 0; i < N; i++)
    {
        sem_init(&chopstick[i], 0, 1);
    }

    // Create philosopher threads
    for (int i = 0; i < N; i++)
    {
        id[i] = i;
        pthread_create(&ph[i], NULL, philosopher, &id[i]);
    }

    // Join threads
    for (int i = 0; i < N; i++)
    {
        pthread_join(ph[i], NULL);
    }

    // Destroy semaphores
    for (int i = 0; i < N; i++)
    {
        sem_destroy(&chopstick[i]);
    }

    return 0;
}
