#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

#define Max 30

int capacite = 0;
int entrer = 2;
int sortie = 1;

pthread_mutex_t lock;

void* entrer(void* arg){
    while(1){

        pthread_mutex_lock(&lock);
        if(capacite < Max){
            capacite+=entrer;

            if (capacite > MAX)
                capacite = MAX;

            printf("Voiture entre → capacite = %d\n", capacite);
        }
        pthread_mutex_unlock(&lock);

    }
}

void* sortie(void* arg){
    while(1){
        pthread_mutex_lock(&lock);
        if(capacite>0){
            capacite-=sortie;

            if (capacite < 0)
                capacite = 0;
            
            printf("Voiture sort → capacite = %d\n", capacite);
        }
        pthread_mutex_unlock(&lock);
    }
}

int main(){
    pthread_t t1, t2;

    pthread_mutex_init(&lock, NULL);

    pthread_create(&t1, NULL, entrer, NULL);
    pthread_create(&t2, NULL, sortie, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

}