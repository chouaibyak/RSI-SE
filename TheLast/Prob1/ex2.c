#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

int main(){
    mkfifo("tube", 0666);

    int n = fork();
    int n1 = fork();

    if(n==0){
        //p1 ecrit dans pipe
        int f = open("tube", O_WRONLY);
        dup2(f, 1);
        close(f);
        execlp("ls ", "ls", "-l", NULL);
    }
    if(n1==0){
        //p2 lit depuis pipe
        int f = open("tube", O_RDONlY);
        dup2(f, 0);
        close(f);
        execlp("grep ", "grep ","c",  NULL);
    }
}