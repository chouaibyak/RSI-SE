#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

int main(){
    char buf[100];
    int f;
    int f2;
    int n;

    f=open("test.txt", O_RDONLY);
    n=read(f, buf, sizeof(buf));
    close(f);

    f2=open("destination.txt", O_WRONLY);
    write(f2, buf, n);
    close(f);
}