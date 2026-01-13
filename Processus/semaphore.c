#include <stdio.h>
#include <unistd.h>
#include <semaphore.h>
#include <fcntl.h>
#include <sys/wait.h>

int main(){
    sem_t *s = sem_open("/mon_sema", O_CREAT, 0644, 1);

    int n = fork();
    if(n==0){
        sem_wait(s);
        printf("fils : ana dakhl db section critique\n");
        sleep(2);
        printf("fils: ana kharj db \n");
        sem_post(s);
    }else{
        sem_wait(s);
        printf("pere: ana fi section critique");
        sem_post(s);
        wait(NULL);
    }
    sem_close(s);
    sem_unlink("/mon_sema"); // supprimer le sémaphore nommé
    return 0;
}