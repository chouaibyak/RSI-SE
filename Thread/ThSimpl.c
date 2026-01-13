#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

void* nbrpaire(void* arg){
    int numth = *(int*)arg;
    for(int i = 0; i < 10; i++){
        if(i % 2 == 0){
            printf("[thread %d - paire], %d \n",numth, i);
        }
    }
    printf("\n");
    return NULL;
}

void* nbrimpaire(void* arg){
    int numth = *(int*)arg;
    for(int i = 0; i < 10; i++){
        if(i % 2 != 0){
            printf("[thread %d-impaire], %d\n",numth, i);
        }
    }
    printf("\n");
    return NULL;
}

int main(){
    pthread_t t1;
    pthread_t t2;

    int numth1 = 1;
    int numth2 = 2;

    pthread_create(&t1, NULL, nbrimpaire, &numth1);
    pthread_create(&t2, NULL, nbrpaire, &numth2);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    return 0;
}
