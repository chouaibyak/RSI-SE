#include <stdio.h>
#include <unistd.h>

int main() {
    int n = fork();  // création du processus fils

    if (n == 0) {
        // Processus fils
        printf("Processus fils : PID = %d, PID du pere = %d\n", getpid(), getppid());
        //getpid(): id du processus courant
        //getppid(): id du processus parent
    } else if (n > 0) {
        // Processus père
        printf("Processus pere : PID = %d, PID du fils = %d\n", getpid(), n);
        //on'est fait getpid() pour afficher id du parent courant
    } else {
        // Erreur fork
        printf("Erreur lors de la creation du processus fils.\n");
    }

    return 0;
}
