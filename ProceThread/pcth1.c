#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/wait.h>
#include <semaphore.h>
#include <stdlib.h>

int stock = 10;
sem_t s;

void* preparation(void* arg){
    int nbr = *(int*)arg;

    sem_wait(&s);
    if(stock >= nbr){
        stock -= nbr;
        printf("[thread1], nv stocke : %d\n", stock);
    }else{
        printf("[thread1], stock insuffisant\n");
    }
    sem_post(&s);

    free(arg);
    return NULL;
}

void* Livraison(void* arg){
    int nbr = *(int*)arg;

    sem_wait(&s);
    printf("[thread2], la quantite commander %d\n", nbr);
    sem_post(&s);
    
    free(arg);
    return NULL;
}

int main(){

    int t[2];
    pipe(t);

    int n = fork();
    int nbr;

    pthread_t t1;
    pthread_t t2;

    sem_init(&s, 0, 1);

    if(n == 0){
        close(t[1]);

        for(int i = 0; i < 5; i++){
            read(t[0], &nbr, sizeof(int));

            //malloc(sizeof(int))
            //crée une case mémoire pour stocker le nombre,
            //indépendante de la variable nbr dans la boucle.

            //arg1 = nbr / *arg2 = nbr → copie le nombre dans cette 
            //case pour que chaque thread ait sa propre valeur.
            
            int* arg1 = malloc(sizeof(int));
            int* arg2 = malloc(sizeof(int));
            *arg1 = nbr;
            *arg2 = nbr;

            pthread_create(&t1, NULL, preparation, arg1);
            pthread_create(&t2, NULL, Livraison, arg2);

            pthread_join(t1, NULL);
            pthread_join(t2, NULL);
        }

        close(t[0]);
        sem_destroy(&s);

    }else{
        // processus pere
        close(t[0]);
        for(int i = 0; i < 5; i++){
            nbr = i * 2;
            write(t[1], &nbr, sizeof(nbr));
        }
        close(t[1]);
        wait(NULL);
    }

    return 0;
}
