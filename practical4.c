#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <semaphore.h>
#include <fcntl.h>

#define SHM_SIZE 1024 // 1 KB shared memory segment

int main() {
    key_t key = IPC_PRIVATE; // Create a private key for parent/child
    int shmid;
    char *shared_memory;
    sem_t *sem;

    // Step 1: Use shmget() to create a shared memory segment
    shmid = shmget(key, SHM_SIZE, IPC_CREAT | 0666);
    if (shmid < 0) {
        perror("shmget failed");
        exit(1);
    }

    // Step 4: Initialize a named semaphore to synchronize access
    // Sem init to 0 so the reader (child) waits until the writer (parent) posts
    sem = sem_open("/shm_sem", O_CREAT | O_EXCL, 0666, 0);
    if (sem == SEM_FAILED) {
        perror("sem_open failed");
        exit(1);
    }

    // Forking the process
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } 
    else if (pid > 0) { 
        // =====================================================================
        // PARENT PROCESS (Writer)
        // =====================================================================
        
        // Step 2: Use shmat() to attach memory in parent process
        shared_memory = (char *)shmat(shmid, NULL, 0);
        if (shared_memory == (char *)-1) {
            perror("Parent shmat failed");
            exit(1);
        }

        printf("[Parent]: Attatched shared memory. Writing data...\n");
        
        // Step 3: Write data to the shared memory segment
        strncpy(shared_memory, "Hello from the Parent Process! Shared memory works.", SHM_SIZE);
        sleep(1); // Simulate some work
        
        printf("[Parent]: Done writing. Signalling child...\n");
        sem_post(sem); // Signal the child that data is ready

        // Step 5: Clean up - detach memory in parent
        shmdt(shared_memory);
        
        // Wait for child to finish before fully cleaning up the system
        wait(NULL); 
        
        // Step 5 continued: Destroy the shared memory segment and semaphore
        shmctl(shmid, IPC_RMID, NULL);
        sem_close(sem);
        sem_unlink("/shm_sem");
        
        printf("[Parent]: Shared memory and semaphore cleaned up successfully.\n");
    } 
    else { 
        // =====================================================================
        // CHILD PROCESS (Reader)
        // =====================================================================
        
        // Step 4: Use semaphore to wait for the parent to finish writing
        printf("[Child]: Waiting for parent to write data...\n");
        sem_wait(sem); 

        // Step 2: Use shmat() to attach memory in child process
        shared_memory = (char *)shmat(shmid, NULL, 0);
        if (shared_memory == (char *)-1) {
            perror("Child shmat failed");
            exit(1);
        }

        // Step 3: Read data from the shared memory segment
        printf("[Child]: Successfully read data from shared memory: \"%s\"\n", shared_memory);

        // Step 5: Clean up - detach memory in child
        shmdt(shared_memory);
        sem_close(sem);
        exit(0);
    }

    return 0;
}