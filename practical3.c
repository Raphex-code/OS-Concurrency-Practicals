#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t counting_sem;

void* access_resource(void* arg) {
    int thread_id = *(int*)arg;

    printf("Thread %d is waiting to enter...\n", thread_id);
    sem_wait(&counting_sem); // Step 2: Protect with sem_wait

    // Critical Section: Max 3 threads can be here at once
    printf("--> Thread %d has ENTERED the critical section.\n", thread_id);
    sleep(2); // Hold the resource briefly
    printf("<-- Thread %d is LEAVING the critical section.\n", thread_id);

    sem_post(&counting_sem); // Step 2: Release with sem_post
    return NULL;
}

int main() {
    int num_threads = 6;
    pthread_t threads[num_threads];
    int thread_ids[num_threads];

    // Step 1 & 4: Initialize counting semaphore to allow 3 threads max
    sem_init(&counting_sem, 0, 3); 

    for (int i = 0; i < num_threads; i++) {
        thread_ids[i] = i + 1;
        pthread_create(&threads[i], NULL, access_resource, &thread_ids[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&counting_sem);
    return 0;
}