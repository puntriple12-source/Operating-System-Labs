## Thread Synchronization: Mutex and Semaphore

## overview

This lab uses C and pthreads to control access to shared resources. A mutex fixes the bank account race condition, and a semaphore limits a simulated database connection pool to 3 connections at a time.

## Learning Objectives


Protect a critical section with pthread_mutex_lock() and pthread_mutex_unlock().
Limit concurrent access with sem_wait() and sem_post().
Explain how a thread can be left waiting forever.
Explain the effect of a mutex on parallelism.
Compare a mutex with a semaphore.


## Task A: Securing the Bank Account with a Mutex

![Header Files and Shared Variables (bank_mutex.c)](./images/Image-1.png)

The required header files are included. The global variable bank_balance starts at 1000, and account_lock is the mutex that protects it.

![Depositor Thread Function](./images/Image-2.png)

The depositor adds 10 to bank_balance 100,000 times. The mutex is locked before each update and unlocked after it.

![Withdrawer Thread Function](./images/Image-3.png)

The withdrawer subtracts 10 100,000 times using the same mutex, so the two threads cannot update the balance at the same time.

![main() Function for Mutex and Threads](./images/Image-4.png)

main() initializes the mutex, creates both threads, waits for them with pthread_join(), prints the balance and destroys the mutex.

## Compile, Run and Output

![Compilation and Output of bank_mutex.c](./images/Image-5.png)

The final balance is exactly 1000. Only one thread can be in the critical section at a time, so no update is lost.


## Task B: Database Connection Pool with a Semaphore


## Author
Triple

