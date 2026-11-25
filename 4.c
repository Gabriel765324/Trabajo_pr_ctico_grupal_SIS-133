#include "stdio.h"
#include "math.h"
#include "unistd.h"
#include "sys/types.h"
#include "sys/wait.h"
#include "sys/mman.h"
#include "pthread.h"
#include "stdlib.h"
#include "semaphore.h"
const int n = 8;
sem_t Sem_foro;
void* Parquear(void* N_mero){
    sem_wait(&Sem_foro);
    printf("Auto %d estacionado.\n", *(int*)N_mero);
    sleep(2);
    printf("Auto %d saliendo.\n", *(int*)N_mero);
    sem_post(&Sem_foro);
}
int main(int argc, char *argv[]){
    sem_init(&Sem_foro, 0, 3);
    pthread_t Hilos[n];
    int a[n];
    for(int i = 0; i < n; i++){
        a[i] = i;
        pthread_create(&Hilos[i], NULL, Parquear, &a[i]);
    }
    for(int i = 0; i < n; i++) pthread_join(Hilos[i], NULL);
    sem_destroy(&Sem_foro);
    return 0;
}