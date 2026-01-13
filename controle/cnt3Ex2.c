#include <stdio.h>
#include <pthread.h>

#define N 2  // taille matrice (doit être pair)

int A[N][N] = {
    {1, 2},
    {3, 1}
};

int B[N][N] = {
    {3, 1},
    {1, 2}
};

int C[N][N]; // matrice résultat

void* multipleM(void* arg){
    int a = *(int*)arg;
    int i, j, k;

    if(a == 1){
        // moitié supérieure (lignes 0 à N/2 -1)
        for(i = 0; i < N/2; i++){
            for(j = 0; j < N; j++){
                C[i][j] = 0;
                for(k = 0; k < N; k++){
                    C[i][j] += A[i][k] * B[k][j];
                }
            }
        }
    } else if(a == 2){
        // moitié inférieure (lignes N/2 à N-1)
        for(i = N/2; i < N; i++){
            for(j = 0; j < N; j++){
                C[i][j] = 0;
                for(k = 0; k < N; k++){
                    C[i][j] += A[i][k] * B[k][j];
                }
            }
        }
    }

    return NULL;
}

int main(){
    pthread_t t1, t2;
    int a = 1;
    int b = 2;

    pthread_create(&t1, NULL, multipleM, &a);
    pthread_create(&t2, NULL, multipleM, &b);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    // afficher la matrice C
    printf("Résultat de C = A x B :\n");
    for(int i = 0; i < N; i++){
        for(int j = 0; j < N; j++){
            printf("%d ", C[i][j]);
        }
        printf("\n");
    }

    return 0;
}
