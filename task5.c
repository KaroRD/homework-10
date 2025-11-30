#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <stdlib.h>

#define K 3
#define N 5

sem_t printers;
pthread_mutex_t counter_lock;
int active_printers = 0;

void* print_job(void* arg) {
    int id = *(int*)arg;

    sem_wait(&printers);

    pthread_mutex_lock(&counter_lock);
    active_printers++;
    printf("Thread %d START printing. Active printers = %d\n", id, active_printers);
    pthread_mutex_unlock(&counter_lock);

    usleep(100000 + (rand() % 200000));

    pthread_mutex_lock(&counter_lock);
    active_printers--;
    printf("Thread %d END printing.   Active printers = %d\n", id, active_printers);
    pthread_mutex_unlock(&counter_lock);

    sem_post(&printers);

    return NULL;
}

int main() {
    pthread_t threads[N];
    int ids[N];

    sem_init(&printers, 0, K);
    pthread_mutex_init(&counter_lock, NULL);

    for (int i = 0; i < N; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, print_job, &ids[i]);
    }

    for (int i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&printers);
    pthread_mutex_destroy(&counter_lock);

    return 0;
}

