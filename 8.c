#include "stdio.h"
#include "math.h"
#include "unistd.h"
#include "sys/types.h"
#include "sys/wait.h"
#include "sys/mman.h"
#include "pthread.h"
#include "stdlib.h"
#include "semaphore.h"
#include "time.h"
#include "limits.h"
const int n = 5, Iteraciones = 22;
int Arreglo[5];
sem_t Sem_foro_lleno, Sem_foro_vac_o;
pthread_mutex_t M_tex = PTHREAD_MUTEX_INITIALIZER;
int Productor = 0, Consumidor = 0;
void* Producir(void* Argumento){
    for(int i = 0; i < Iteraciones; i++){
        int Aleatorio = random();
        sem_wait(&Sem_foro_vac_o);
        pthread_mutex_lock(&M_tex);
        Arreglo[Consumidor] = Aleatorio;
        Productor = (Productor + 1) % n;
        pthread_mutex_unlock(&M_tex);
        sem_post(&Sem_foro_lleno);
    }
}
void* Consumir(void* Argumento){
    for(int i = 0; i < Iteraciones; i++){
        sem_wait(&Sem_foro_lleno);
        pthread_mutex_lock(&M_tex);
        printf("Dato: %d.\n", Arreglo[Consumidor]);
        Consumidor = (Consumidor + 1) % n;
        pthread_mutex_unlock(&M_tex);
        sem_post(&Sem_foro_vac_o);
    }
}
int main(){
    srandom(time(NULL));
    sem_init(&Sem_foro_lleno, 0, 0);
    sem_init(&Sem_foro_vac_o, 0, n);
    pthread_t Hilos[4];
    for(int i = 0; i < 2; i++) pthread_create(&Hilos[i], NULL, Producir, NULL);
    for(int i = 2; i < 4; i++) pthread_create(&Hilos[i], NULL, Consumir, NULL);
    for(int i = 0; i < 4; i++) pthread_join(Hilos[i], NULL);
    sem_destroy(&Sem_foro_lleno);
    sem_destroy(&Sem_foro_vac_o);
    pthread_mutex_destroy(&M_tex);
    return 0;
}