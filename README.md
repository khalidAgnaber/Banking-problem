# Banking Problem - Process Synchronization

This project demonstrates inter-process communication (IPC) and process synchronization using shared memory and custom semaphores in a banking scenario. Three processes (P1, P2, and P3) perform transactions on a shared bank balance, illustrating how processes can coordinate access to shared resources.

## Overview

The banking problem is a classic synchronization exercise where multiple processes need to safely access and modify a shared bank account balance. This implementation uses:

- **Shared Memory**: To store the balance and semaphores that all processes can access
- **Custom Semaphores**: For synchronization between processes
- **POSIX Shared Memory API**: Using `shmget()`, `shmat()`, `shmdt()`, and `shmctl()`

## Problem Description

Three processes need to perform operations on a shared bank balance:
- **P1**: Initializes the balance to 100 and withdraws 50
- **P2**: Adds 25 to the balance
- **P3**: Adds 16 to the balance

The challenge is ensuring that these operations happen in a synchronized manner to prevent race conditions and ensure data consistency.

## Components

### P1.c (Initializer Process)
- Creates the shared memory segment
- Initializes:
  - Balance: 100
  - Semaphore 1: 0
  - Semaphore 2: 0
- Performs transaction: Balance = Balance - 50
- Signals semaphore 1 (allowing P2 to proceed)
- Waits 5 seconds
- Cleans up and destroys the shared memory segment

### P2.c (Transaction Process)
- Attaches to the existing shared memory segment
- Waits on semaphore 1 (blocks until P1 signals)
- Reads the balance
- Performs transaction: Balance = Balance + 25
- Signals semaphore 2 (allowing P3 to proceed)
- Detaches from shared memory

### P3.c (Transaction Process)
- Attaches to the existing shared memory segment
- Waits on semaphore 2 (blocks until P2 signals)
- Reads the balance
- Performs transaction: Balance = Balance + 16
- Signals semaphore 2 (releases the semaphore)
- Detaches from shared memory

## Synchronization Mechanism

The synchronization follows this sequence:
1. **P1** initializes resources and signals `sem_1`
2. **P2** waits on `sem_1`, performs its transaction, then signals `sem_2`
3. **P3** waits on `sem_2`, performs its transaction, then signals `sem_2` again

This ensures that:
- P1 must run first (creates the shared memory)
- P2 runs after P1 completes
- P3 runs after P2 completes
- Operations are serialized to prevent race conditions

### Custom Semaphore Implementation

The project uses a simple custom semaphore implementation:
- `wait_sem(int *sem)`: Busy-waits while semaphore is ≤ 0, then decrements it
- `signal_sem(int *sem)`: Increments the semaphore

**Note**: This is a busy-wait implementation and is for educational purposes. Production code should use proper POSIX semaphores or mutexes.

## Shared Memory Layout

The shared memory segment (3 integers) is organized as:
```
[0] Balance    (initial value: 100)
[1] Semaphore 1 (initial value: 0)
[2] Semaphore 2 (initial value: 0)
```

## Compilation

Compile each program separately:

```bash
gcc -o P1 P1.c
gcc -o P2 P2.c
gcc -o P3 P3.c
```

Or compile all at once:

```bash
gcc -o P1 P1.c && gcc -o P2 P2.c && gcc -o P3 P3.c
```

## Execution

**Important**: Run the processes in this order:

1. **Terminal 1** - Start P1 (runs for 5 seconds):
   ```bash
   ./P1
   ```

2. **Terminal 2** - Start P2 (should wait for P1):
   ```bash
   ./P2
   ```

3. **Terminal 3** - Start P3 (should wait for P2):
   ```bash
   ./P3
   ```

Alternatively, you can run them in sequence from a single terminal:

```bash
./P1 & sleep 1 && ./P2 & sleep 1 && ./P3
```

## Expected Output

### P1 Output:
```
Shared memory and semaphores are set up.
The initial balance: 100
Balance updated by P1 to: 50
```

### P2 Output:
```
Balance before change: 50
Balance updated by 2 to: 75
```

### P3 Output:
```
Balance before change: 75
Balance updated by P3 to: 91
```

## Final Balance Calculation

- Initial: 100
- P1 withdraws: -50 → 50
- P2 adds: +25 → 75
- P3 adds: +16 → 91

**Expected final balance: 91**

