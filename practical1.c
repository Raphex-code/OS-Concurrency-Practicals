#include <stdio.h>
#include <pthread.h>

#define NUM_THREADS 5
#define ITERATIONS 100000

int counter = 0;
pthread_mutex_t lock; // Step 1: Initialize mutex variable

void* increment_counter(void* arg) {
    int use_mutex = *(int*)arg;

    for (int i = 0; i < ITERATIONS; i++) {
        if (use_mutex) {
            pthread_mutex_lock(&lock);   // Step 3: Protect counter
            counter++;
            pthread_mutex_unlock(&lock);
        } else {
            counter++; // Unprotected: causes race conditions
        }
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int use_mutex = 1; // Change to 0 to see the incorrect, non-deterministic value

    pthread_mutex_init(&lock, NULL);

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, increment_counter, &use_mutex);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Expected Counter: %d\n", NUM_THREADS * ITERATIONS);
    printf("Actual Counter:   %d\n", counter);

    pthread_mutex_destroy(&lock);
    return 0;
}