#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/stat.h>
#include <semaphore.h>
#include <fcntl.h>
#include <string.h>
#include <stdlib.h>

int stock = 10;
sem_t s;

void* preparation(void* arg){
    int nbr = *(int*)arg;

    sem_wait(&s);
    if(stock >= nbr){
        stock -= nbr;
        FILE* f = fopen("journal.txt", "a");
        fprintf(f, "Commande %d traitée par Thread Préparation. Stock restant : %d\n", nbr, stock);
        fclose(f);
    } else {
        printf("Stock insuffisant pour %d!\n", nbr);
    }
    sem_post(&s);
    free(arg);
    return NULL;
}

void* livraison(void* arg){
    int nbr = *(int*)arg;
    sem_wait(&s);
    printf("La commande de quantité %d a été livrée.\n", nbr);

    FILE* f = fopen("journal.txt", "a");
    fprintf(f, "Commande %d traitée par Thread Livraison. Stock restant : %d\n", nbr, stock);
    fclose(f);

    sem_post(&s);
    free(arg);
    return NULL;
}

int main(){
    char buf[100];
    int t[2];
    pipe(t);

    int n = fork();

    sem_init(&s, 0, 1);
    pthread_t t1, t2;

    if(n == 0){
        close(t[1]);
        int n_read = read(t[0], &buf, sizeof(buf));
        buf[n_read] = '\0';

        char *token = strtok(buf, " ");
        while(token != NULL){
            int* arg1 = malloc(sizeof(int));
            int* arg2 = malloc(sizeof(int));
            *arg1 = atoi(token);
            *arg2 = atoi(token);

            pthread_create(&t1, NULL, preparation, arg1);
            pthread_create(&t2, NULL, livraison, arg2);

            pthread_join(t1, NULL);
            pthread_join(t2, NULL);

            token = strtok(NULL, " ");
        }

        close(t[0]);
        sem_destroy(&s);
    } else {
        close(t[0]);
        int f = open("commande.txt", O_RDONLY);
        int n_read = read(f, buf, sizeof(buf));
        write(t[1], &buf, n_read);
        close(f);
        close(t[1]);
    }

    return 0;
}