#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <unistd.h>

// Custom wait function for semaphore
void wait_sem(int *sem) {
    while(*sem <= 0)
        ;
    (*sem)--;
}

// Custom signal function for semaphore
void signal_sem(int *sem) {
    (*sem)++;
}

int main() {
    int shmid;
    int *shared_data;
    const int SHM_SIZE = 3*sizeof(int);  // Define a suitable size for the shared memory segment
    const key_t SHM_KEY = 1234; // Define a key for the shared memory segment

    // Create or attach to the shared memory segment
    shmid = shmget(SHM_KEY, SHM_SIZE, 0666 | IPC_CREAT);
    if (shmid < 0) {
        perror("shmget");
        exit(EXIT_FAILURE);
    }

    // Attach the shared memory segment
    shared_data = (int *)shmat(shmid, NULL, 0);
    if (shared_data == (int *)-1) {
        perror("shmat");
        exit(EXIT_FAILURE);
    }

    // Initialize the Balance and Semaphores
    int *balance = shared_data;
    int *sem_1 = shared_data + 1;
    int *sem_2 = shared_data + 2;

    *balance = 100;  // Initial balance
    *sem_1 = 0;
    *sem_2 = 0;

    printf("Shared memory and semaphores are set up.\n");
    printf("The initial balance: %d\n", *balance);

    *balance = *balance - 50;  // Modify balance
    printf("Balance updated by P1 to: %d\n", *balance);
    signal_sem(sem_1); //Increment the sem by 1
    //Attaches the shared memory segment to the program's address space.
    
    sleep(5);

    // Detach from the shared memory segment
    if (shmdt(shared_data) == -1) {
        perror("shmdt");
        exit(EXIT_FAILURE);
    }

    // Destroy the shared memory segment
    if (shmctl(shmid, IPC_RMID, NULL) == -1) {
        perror("shmctl");
        exit(EXIT_FAILURE);
    }

    return 0;
}
