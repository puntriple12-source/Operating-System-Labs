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

![Header Files and Semaphore Declaration (db_semaphore.c)](./images/Image-6.png)

The required header files are included. The global semaphore db_pool represents the database connection pool, which allows 3 connections at a time.

![db_client Thread Function](./images/Image-7.png)

Each client thread calls sem_wait(&db_pool) to acquire a connection, prints that it acquired one, sleeps for 2 seconds to simulate database work, prints that it is releasing the connection, and calls sem_post(&db_pool) to return the connection to the pool.

![main() Function for Semaphore and Threads](./images/Image-8.png)

main() initializes db_pool with sem_init(&db_pool, 0, 3), creates 5 client threads, waits for all of them with pthread_join(), and destroys the semaphore with sem_destroy().

![Compilation and Output of db_semaphore.c](./images/Image-9.png)

Only 3 threads can use a connection at once. The first 3 acquire immediately, and the remaining 2 wait in sem_wait() until a connection is released with sem_post(). No more than 3 concurrent database connections are ever active.


## Observation
```bash
Task A. The balance was 1000 in every test run.

Task B. No more than 3 threads held a connection at once. The program took about 4 seconds (two rounds of 2 seconds).
```

## Discussion Questions

1. **What if Thread A locks the mutex and crashes before unlocking?**

It depends on how it fails. A crash such as a segmentation fault normally ends the whole process, including all its threads. If only Thread A ends (for example, with pthread_exit()) while holding the lock, the mutex stays locked. Thread B then waits forever in pthread_mutex_lock(), and main() waits forever in pthread_join().

The program is stuck permanently, which is often described as a deadlock. Strictly, a classic deadlock involves threads waiting on each other in a cycle; here the lock owner is gone. A robust mutex can detect this and let another thread recover.

2. **Does a mutex increase or decrease parallelism?**

It decreases it. Only one thread can be inside the critical section, so other threads that need the lock must wait, even if a CPU core is free. This can lower CPU utilization, and locking adds overhead. Code outside the critical section can still run in parallel. In this program almost all the work is inside the lock, so there is little parallelism. The benefit is a correct result.

3. **Mutex versus semaphore**

A mutex is a lock held by one thread at a time, and the thread that locks it should unlock it. A semaphore is a counter: sem_wait() decreases it (waiting if it is 0) and sem_post() increases it. It has no owner, and it can allow several threads at once.

If a mutex replaced the semaphore in Scenario 2, only one thread could use the database at a time. The other four would wait, and the program would take about 10 seconds instead of 4.

## Conclusion

A mutex removes the race condition by allowing one thread at a time into the critical section. A semaphore allows a fixed number of threads to share a resource. Synchronization gives correct and controlled behaviour, but it reduces parallelism and must be used carefully to avoid threads waiting forever.

## Author
Triple pun magar(250652)


