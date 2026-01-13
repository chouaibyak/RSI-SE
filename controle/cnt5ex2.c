#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>

int main() {
    // créer le pipe nommé
    mkfifo("monpipe", 0666);

    int pid = fork();

    if (pid == 0) {
        // 🔹 Processus 1 : date
        int fd = open("monpipe", O_WRONLY);
        dup2(fd, 1);   // rediriger stdout vers pipe
        close(fd);

        execlp("date", "date", NULL);
    } else {
        // 🔹 Processus 2 : wc -l
        int fd = open("monpipe", O_RDONLY);
        dup2(fd, 0);   // rediriger stdin depuis pipe
        close(fd);

        execlp("wc", "wc", "-l", NULL);
    }

    return 0;
}
