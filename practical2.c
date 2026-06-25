#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h> // For sleep()

#define BUFFER_SIZE 5

int buffer[BUFFER_SIZE];
int in = 0;
int out = 0;

sem_t mutex;
sem_t empty;
sem_t full;

void* producer(void* arg) {
    for(int i = 0; i < 10; i++) {
        sem_wait(&empty); // Wait for an empty slot
        sem_wait(&mutex); // Lock the buffer

        // Produce an item (Step 2)
        buffer[in] = i * 10; 
        printf("Producer added: %d at index %d\n", buffer[in], in);
        in = (in + 1) % BUFFER_SIZE;

        sem_post(&mutex); // Unlock the buffer
        sem_post(&full);  // Signal that buffer has an item
        
        sleep(1); // Simulate different speeds (Note from manual)
    }
    return NULL;
}

void* consumer(void* arg) {
    for(int i = 0; i < 10; i++) {
        sem_wait(&full);  // Wait for a full slot
        sem_wait(&mutex); // Lock the buffer

        // Consume an item (Step 3)
        int item = buffer[out];
        printf("Consumer removed: %d from index %d\n", item, out);
        out = (out + 1) % BUFFER_SIZE;

        sem_post(&mutex); // Unlock the buffer
        sem_post(&empty); // Signal that buffer has an empty slot

        sleep(2); // Consumer runs slower than producer
    }
    return NULL;
}

int main() {
    pthread_t prod_tid, cons_tid;

    // Step 4: Initialize semaphores
    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);

    pthread_create(&prod_tid, NULL, producer, NULL);
    pthread_create(&cons_tid, NULL, consumer, NULL);

    pthread_join(prod_tid, NULL);
    pthread_join(cons_tid, NULL);

    sem_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);

    return 0;
}