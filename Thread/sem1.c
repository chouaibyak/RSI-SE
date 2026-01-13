#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

sem_t s;
int cmpt = 0;

void* incrementer(void* arg){
    int nomth = *(int*)arg;
    sem_wait(&s);
    for(int i =0;i<=5;i++){
        printf("[thread %d], %d\n", nomth, i);
    }
    sem_post(&s);
}

int main(){
    pthread_t t1, t2, t3;
    sem_init(&s, 0, 1);

    int nomth1 = 1;
    int nomth2 = 2;
    int nomth3 = 3;

    pthread_create(&t1,NULL, incrementer, &nomth1);
    pthread_create(&t2,NULL, incrementer, &nomth2);
    pthread_create(&t3,NULL, incrementer, &nomth3);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    sem_destroy(&s);
    return 0;

}