#include <unistd.h>
#include <stdio.h>
#include <sys/wait.h>

int main(){
    int t[2];
    pipe(t);
    int n=fork();

    if(n==0){
        char c[100];
        close(t[1]);//fermer ecriture
        read(t[0], &c, sizeof(c));
        close(t[0]);
        printf("%s\n", c);
        printf("wach hadchi li glti hhh!\n");

    }else{
        close(t[0]); //fermer la lecture
        char c[] = "fils ila smitk rajl 9ra had msg";
        write(t[1], &c, sizeof(c));
        close(t[1]); //fermer ecriture
    }
}