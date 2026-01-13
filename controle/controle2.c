#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

sem_t sem_write;
sem_t sem_read;

int t[2];

char buf[100];

void* ecrire(void* arg){
    sem_wait(&sem_write);
    int f = open("fich1.txt", O_WRONLY| O_CREAT, 0666);
    write(f, "10 20 2 1 5 34", strlen("10 20 2 1 5 34"));
    close(f);
    sem_post(&sem_read);
}

void* lire(void* arg){
    sem_wait(&sem_read);
    int f = open("fich1.txt", O_RDONLY);
    read(f, buf, sizeof(buf));
    close(f);
    sem_post(&sem_write);
}

void* ecrirefich2(void* arg){
    read(t[0], buf, sizeof(buf));
    int f = open("fich2.txt", O_WRONLY | O_CREAT, 0666);
    write(f, buf, strlen(buf));
    close(f);
}



int main(){
    pipe(t);

    int n = fork();

    sem_init(&sem_read, 0, 0);
    sem_init(&sem_write, 0, 1);

    pthread_t t1, t2, t3;

    if(n==0){
        //processus P2
        close(t[1]);
        pthread_create(&t3, NULL, ecrirefich2, NULL);
        pthread_join(t3, NULL);
        close(t[0]);
    }else{
        //processus P1
        close(t[0]);
        pthread_create(&t1, NULL, ecrire, NULL);
        pthread_create(&t2, NULL, lire, NULL);

        pthread_join(t1, NULL);
        pthread_join(t2, NULL);

        write(t[1], buf, strlen(buf));
        close(t[1]);
    }
}