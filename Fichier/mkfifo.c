#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <stdio.h>

int main(){
    int f_read, f_write;
    char buf[10];

    mkfifo("tube_fifo", 0666);

    f_read = open("tube_fifo", O_RDONLY | O_NONBLOCK);
    f_write = open("tube_fifo", O_WRONLY);

    write(f_write, "salut", 5);
    close(f_write);

    int n = read(f_read, buf, 5);
    buf[n] = '\0';
    printf("Recue: %s\n", buf);
    close(f_read);

    return 0;
}
