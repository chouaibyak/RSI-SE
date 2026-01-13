#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {

    int nbr;
    printf("Entrez un nombre N : ");
    scanf("%d", &nbr);

    int t[2];
    pipe(t);

    int n = fork();
    if(n==0){
        close(t[0]); //le fils ferme la lecture
        int s =0;
        for(int i=0;i<=nbr;i++){
            s+=i;
        }
        write(t[1], &s, sizeof(s));
        close(t[1]);
    }else{
        close(t[1]);
        int s;
        read(t[0], &s, sizeof(s));
        close(t[0]);
        printf("le pere affiche le resulat: %d", s);
    }
}
