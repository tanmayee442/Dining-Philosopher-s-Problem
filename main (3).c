#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5  
#define THINKING 0
#define HUNGRY 1
#define EATING 2
#define LEFT (ph_num + 4) % N
#define RIGHT (ph_num + 1) % N

int state[N];
int phil[N] = {0, 1, 2, 3, 4};
sem_t mutex;
sem_t S[N];

void test(int ph_num)
{
    if (state[ph_num] == HUNGRY &&
        state[LEFT] != EATING &&
        state[RIGHT] != EATING)
    {
        state[ph_num] = EATING;
        sleep(1);
        printf("\nPhilosopher %d takes fork %d and %d", ph_num + 1, LEFT + 1, ph_num + 1);
        printf("\nPhilosopher %d is Eating", ph_num + 1);
        sem_post(&S[ph_num]);
    }
}

void take_fork(int ph_num)
{
    sem_wait(&mutex);
    state[ph_num] = HUNGRY;
    printf("\nPhilosopher %d is Hungry", ph_num + 1);
    test(ph_num);
    sem_post(&mutex);
    sem_wait(&S[ph_num]);
    sleep(1);
}

void put_fork(int ph_num)
{
    sem_wait(&mutex);
    state[ph_num] = THINKING;
    printf("\nPhilosopher %d putting fork %d and %d down", ph_num + 1, LEFT + 1, ph_num + 1);
    printf("\nPhilosopher %d is Thinking", ph_num + 1);
    test(LEFT);
    test(RIGHT);
    sem_post(&mutex);
}

void *philosopher(void *num)
{
    int *i = num;

    for (int j = 0; j < 3; j++) 
    {
        sleep(1);
        take_fork(*i);
        sleep(2);
        put_fork(*i);
    }
}

int main()
{
    int i;
    pthread_t thread_id[N];

    sem_init(&mutex, 0, 1);

    for (i = 0; i < N; i++)
        sem_init(&S[i], 0, 0);

    for (i = 0; i < N; i++)
    {
        pthread_create(&thread_id[i], NULL, philosopher, &phil[i]);
        printf("\nPhilosopher %d is Thinking", i + 1);
    }

    for (i = 0; i < N; i++)
        pthread_join(thread_id[i], NULL);

    printf("\n\nAll philosophers have finished eating.\n");
    return 0;
}
