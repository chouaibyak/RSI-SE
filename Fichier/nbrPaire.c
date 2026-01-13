#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <stdio.h>
#include <string.h> //pour strtok
#include <stdlib.h> //por atoi

int main(){
    char buf[30];
    int f;
    int n;

    f= open("test.txt", O_WRONLY);
    
    //ecrire dans fichier nbr
    write(f, "10 20 30 5 3 4 2", 16);
    close(f);

    f=open("test.txt", O_RDONLY);
    n = read(f, buf, sizeof(buf));
    close(f);

    //strtok convertir "10 12 33" => "10" "12" "33"
    char *token = strtok(buf, " ");
    while(token != NULL){
        //atoi convertir "10"=> 10 nbr entier
        int val = atoi(token);
        if(val%2 == 0){
            printf("pair: %d\n", val);
        }
        token = strtok(NULL, " ");
    }

}