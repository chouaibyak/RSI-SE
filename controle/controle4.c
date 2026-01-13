#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>

#define TAILLE 5

int tampon[TAILLE];
int compteur = 0; // nombre d'éléments dans le tampon

sem_t plein;   // nombre d'éléments disponibles
sem_t vide;    // nombre de places libres
pthread_mutex_t lock;

void* producteur(void* arg){
    for(int i = 0; i < 5; i++){
        int element = rand() % 100;

        sem_wait(&vide);             // attendre place libre
        pthread_mutex_lock(&lock);   // protéger le tampon

        tampon[compteur] = element;
        printf("Produit: %d\n", element);
        compteur++;                  // augmenter le nombre d'éléments

        pthread_mutex_unlock(&lock);
        sem_post(&plein);            // signaler élément disponible
    }
    return NULL;
}

void* consommateur(void* arg){
    for(int i = 0; i < 5; i++){
        sem_wait(&plein);            // attendre élément disponible
        pthread_mutex_lock(&lock);   // protéger le tampon

        compteur--;                  // diminuer le nombre d'éléments
        int element = tampon[compteur];
        printf("Consommé: %d\n", element);

        pthread_mutex_unlock(&lock);
        sem_post(&vide);             // signaler place libre
    }
    return NULL;
}

int main(){
    pthread_t t1, t2;

    pthread_mutex_init(&lock, NULL);
    sem_init(&plein, 0, 0);        // aucun élément au départ
    sem_init(&vide, 0, TAILLE);    // toutes les places libres

    pthread_create(&t1, NULL, producteur, NULL);
    pthread_create(&t2, NULL, consommateur, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    pthread_mutex_destroy(&lock);
    sem_destroy(&plein);
    sem_destroy(&vide);

    return 0;
}
