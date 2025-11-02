#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <semaphore.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>

// Custom wait function for semaphore
void wait_sem(int *sem) {
    while (*sem < 0)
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
    const int SHM_SIZE = 3*sizeof(int);  // Sufficient size for the shared memory segment
    const key_t SHM_KEY = 1234;     // Key for the shared memory segment

    // Attach to the existing shared memory segment
    shmid = shmget(SHM_KEY, SHM_SIZE, 0666);
    if (shmid < 0) {
        perror("shmget");
        exit(EXIT_FAILURE);
    }

    // Attach the shared memory segment to the process's address space
    shared_data = (int *)shmat(shmid, NULL, 0);
    if (shared_data == (int *)-1) {
        perror("shmat");
        exit(EXIT_FAILURE);
    }

    int *balance = shared_data;  // Pointer to the balance
    int *sem_2 = shared_data + 2;  // Pointer to the second semaphore

    // Wait to ensure safe reading
    wait_sem(sem_2);
    
     printf("Balance before change: %d\n", *balance);
    // Update balance
    (*balance) += 16;
    printf("Balance updated by P3 to: %d\n", *balance);

    

    // Signal that reading is done
    signal_sem(sem_2);

    // Detach from the shared memory segment
    if (shmdt(shared_data) == -1) {
        perror("shmdt");
        exit(EXIT_FAILURE);
    }

    return 0;
}
