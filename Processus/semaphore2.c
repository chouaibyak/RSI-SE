#include <unistd.h>
#include <stdio.h>
#include <semaphore.h>
#include <fcntl.h>
#include <sys/wait.h>

int main(){
    sem_t *s = sem_open("/mon_sem", O_CREAT, 0644, 1);

    int n1 = fork();


    if(n1 == 0){ // fils 1
        sem_wait(s);
        printf("Client 1 entre dans le guichet\n");
        sleep(3);
        printf("Client 1 sort du guichet\n");
        sem_post(s);
        return 0; // fils 1 termine
    }

    // seulement le père crée le deuxième fils
    int n2 = fork();


    if(n2 == 0){ // fils 2
        sem_wait(s);
        printf("Client 2 entre dans le guichet\n");
        sleep(3);
        printf("Client 2 sort du guichet\n");
        sem_post(s);
        return 0; // fils 2 termine
    }

    // père attend les deux fils
    wait(NULL);
    wait(NULL);

    sem_close(s);
    sem_unlink("/mon_sem");

    return 0;
}
