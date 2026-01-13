#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <dirent.h>

int main(){
    DIR *d;
    struct dirent *f;
    
    d=open("/proc");

    while((f=readdir(d))!=NULL){
        if(f->name[0] = '0' && f->name[0] = '9'){
            printf("%s\n", f->name[0]);
        }
    }
    closedir(d);

}