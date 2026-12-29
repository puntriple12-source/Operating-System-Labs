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


