#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define ITERATIONS 100000

pthread_mutex_t account_lock;

volatile int bank_balance = 1000;

void *depositor(void *arg)
{
    (void)arg;
    for (int i = 0; i < ITERATIONS; i++) {
        pthread_mutex_lock(&account_lock);
        bank_balance = bank_balance + 10;
        pthread_mutex_unlock(&account_lock);
    }
    return NULL;
}

void *withdrawer(void *arg)
{
    (void)arg;
    for (int i = 0; i < ITERATIONS; i++) {
        pthread_mutex_lock(&account_lock);
        bank_balance = bank_balance - 10;
        pthread_mutex_unlock(&account_lock);
    }
    return NULL;
}

int main(void)
{
    pthread_t a, b;
    pthread_mutex_init(&account_lock, NULL);

    if (pthread_create(&a, NULL, depositor, NULL) != 0 ||
        pthread_create(&b, NULL, withdrawer, NULL) != 0) {
        fprintf(stderr, "pthread_create failed\n");
        return EXIT_FAILURE;
    }

    pthread_join(a, NULL);
    pthread_join(b, NULL);

    printf("Expected balance: 1000\n");
    printf("Final balance:    %d\n", bank_balance);
    pthread_mutex_destroy(&account_lock);
    return 0;
}

