#include "stdio.h"
#include "math.h"
#include "unistd.h"
#include "sys/types.h"
#include "sys/wait.h"
#include "sys/mman.h"
#include "pthread.h"
#include "stdlib.h"
#include "semaphore.h"
typedef struct{
    int i;
    long double* v;
} Argumentos;
const int n = 4;
void* Calcular(void* Argumento){
    int i = (*(Argumentos*)Argumento).i;
    long double* Valores = (*(Argumentos*)Argumento).v;
    for(int j = 0; j <= 2222222; j++) Valores[i] += (long double)4 / (long double)((((j<<2) + i)<<1) + 1);
}
int main(){
    pthread_t Hilos[n];
    long double Valores[n];
    Argumentos Mandar[n];
    for(int i = 0; i < n; i++){
        Valores[i] = (long double)0;
        Mandar[i].i = i;
        Mandar[i].v = Valores;
        pthread_create(&Hilos[i], NULL, Calcular, &Mandar[i]);
    }
    for(int i = 0; i < n; i++) pthread_join(Hilos[i], NULL);
    long double v = 0;
    for(int i = 0; i < n; i++){
        if(i & 1) v -= Valores[i];
        else v += Valores[i];
    }
    printf("%.22Lf\n", v);
    return 0;
}