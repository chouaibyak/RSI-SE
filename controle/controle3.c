#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <semaphore.h>
#include <sys/stat.h>
#include <sys/wait.h>

sem_t s1, s2, s3;

int main() {
    int pipe1[2], pipe2[2];
    int n = 10;

    pipe(pipe1);
    pipe(pipe2);

    sem_init(&s1, 1, 0); // P1 -> P2
    sem_init(&s2, 1, 0); // P2 -> P3
    sem_init(&s3, 1, 0); // P3 -> P4

    /* ===== P1 ===== */
    if (fork() == 0) {
        close(pipe1[0]);
        write(pipe1[1], &n, sizeof(int));
        close(pipe1[1]);

        sem_post(&s1); // autoriser P2
        return 0;
    }

    /* ===== P2 ===== */
    if (fork() == 0) {
        sem_wait(&s1);

        close(pipe1[1]);
        read(pipe1[0], &n, sizeof(int));
        close(pipe1[0]);

        int f = open("fich.txt", O_WRONLY | O_CREAT | O_TRUNC, 0666);
        write(f, &n, sizeof(int));
        close(f);

        sem_post(&s2); // autoriser P3
        return 0;
    }

    /* ===== P3 ===== */
    if (fork() == 0) {
        sem_wait(&s2);

        int f = open("fich.txt", O_RDONLY);
        read(f, &n, sizeof(int));
        close(f);

        close(pipe2[0]);
        write(pipe2[1], &n, sizeof(int));
        close(pipe2[1]);

        sem_post(&s3); // autoriser P4
        return 0;
    }

    /* ===== P4 ===== */
    if (fork() == 0) {
        sem_wait(&s3);

        close(pipe2[1]);
        read(pipe2[0], &n, sizeof(int));
        close(pipe2[0]);

        printf("P4 a reçu : %d\n", n);
        return 0;
    }

    /* Processus parent */
    wait(NULL);
    wait(NULL);
    wait(NULL);
    wait(NULL);

    return 0;
}
