#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

int niveau = 0;
int capacite = 100;
int debit_robinet = 5;
int debit_fuite = 2;

pthread_mutex_t mutex;

void* robinet(void* arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        if (niveau >= capacite) {
            pthread_mutex_unlock(&mutex);
            break;
        }
        niveau += debit_robinet;
        printf("Robinet : niveau = %d\n", niveau);
        pthread_mutex_unlock(&mutex);
        sleep(1);
    }
    pthread_exit(NULL);
}

void* fuite(void* arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        if (niveau >= capacite) {
            pthread_mutex_unlock(&mutex);
            break;
        }
        if (niveau > 0)
            niveau -= debit_fuite;
        printf("Fuite : niveau = %d\n", niveau);
        pthread_mutex_unlock(&mutex);
        sleep(1);
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t t1, t2;
    pthread_mutex_init(&mutex, NULL);

    pthread_create(&t1, NULL, robinet, NULL);
    pthread_create(&t2, NULL, fuite, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    pthread_mutex_destroy(&mutex);
    printf("Baignoire pleine, programme terminé.\n");
    return 0;
}