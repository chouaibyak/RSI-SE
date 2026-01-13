#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/stat.h>

int main(){
    int n = fork();
    int f;

    if(n==0){
        f=open("test.txt", O_WRONLY);
        dup2(f, 1);
        printf("ceci veint du processus fils!\n");
        close(f);
    }else{
        printf("fin du programme!\n");
    }
}