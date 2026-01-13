#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <stdlib.h>

void* sauvgarde(void* arg){
    int cmd = *(int*)arg;
    FILE* f = fopen("commande.txt", "a");
    if(f == NULL) return NULL;
    fprintf(f, "%d\n", cmd);
    fclose(f);
    return NULL;
}

int main(int argc, char* argv[]){
    if(argc != 3){
        printf("error");
    }

    int cmd1 = atoi(argv[1]);
    int cmd2 = atoi(argv[2]);

    int t[2];
    pipe(t);

    int n = fork();

    pthread_t t1, t2;

    if(n == 0){

        close(t[0]);
        int *p1 = malloc(sizeof(int));
        int *p2 = malloc(sizeof(int));
        *p1 = cmd1;
        *p2 = cmd2; 

        write(t[1], &cmd1, sizeof(cmd1));
        write(t[1], &cmd2, sizeof(cmd2));
        close(t[1]);
        exit(0);
    } else {
        close(t[1]);
        int cmd1, cmd2;
        read(t[0], &cmd1, sizeof(cmd1));
        read(t[0], &cmd2, sizeof(cmd2));
        close(t[0]);

        pthread_create(&t1, NULL, sauvgarde, &cmd1);
        pthread_create(&t2, NULL, sauvgarde, &cmd2);

        pthread_join(t1, NULL);
        pthread_join(t2, NULL);
    }

    return 0;
}
