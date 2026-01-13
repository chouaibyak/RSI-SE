#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <stdio.h>

int main(){
    int f;
    
    f= open("test.txt", O_WRONLY);
    dup2(f, 1);
    printf("Redirection réussie ");
    close(f);
}