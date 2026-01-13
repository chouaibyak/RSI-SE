#include <stdio.h>
#include <dirent.h>

int main() {
    DIR *d;
    struct dirent *f;

    d = opendir("/proc");

    while ((f = readdir(d)) != NULL) {
        // Les dossiers dont le nom est un nombre sont des PID
        if (f->d_name[0] >= '0' && f->d_name[0] <= '9') {
            printf("%s\n", f->d_name);
        }
    }
    
    closedir(d);
    return 0;
}
