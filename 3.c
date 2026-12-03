#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <time.h>

#define N 10000000
#define nh 4

int *nums;
long long t_primos = 0;
long long sum_primos = 0;
pthread_mutex_t mtx;

typedef struct {
    int ini;
    int fin;
} Rango;

bool esPrimo(int x) {
    if (x <2) return false;
    if (x==2) return true;
    if (x%2==0) return false;
    for (int i=3; (long long) i*i<=x; i+=2) {
        if (x%i==0) return false;
    }
    return true;
}

void* contarRango(void* arg) {
    Rango* r = (Rango*)arg;

    for (int i=r->ini; i< r->fin; i++) {
        if (esPrimo(nums[i])) {
            pthread_mutex_lock(&mtx);
            t_primos++;
            sum_primos += nums[i];
            pthread_mutex_unlock(&mtx);
        }
    }
    return NULL;
}

int main() {
    nums = (int*)malloc(N * sizeof(int));
    if (nums == NULL) {
        printf("Error al asignar memoria\n");
        return 1;
    }
    srand((unsigned int)time(NULL));
    printf("Generando %d de numeros aleatorios\n", N);
    for(int i=0; i<N; i++) {
        nums[i] = (rand() % 1000000)+1;
    }
    pthread_mutex_init(&mtx, NULL);

    pthread_t hilo[nh];
    Rango rangos[nh];
    int bloque = N / nh;
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);

    for (int h = 0; h < nh; h++) {
        rangos[h].ini = h * bloque;
        rangos[h].fin = (h == nh - 1) ? N : rangos[h].ini + bloque;
        pthread_create(&hilo[h], NULL, contarRango, &rangos[h]);
    }

    for(int h=0;h<nh; h++){
        pthread_join(hilo[h], NULL);
    }
    clock_gettime(CLOCK_MONOTONIC, &t1);
    double tiempo = (t1.tv_sec - t0.tv_sec) + (t1.tv_nsec - t0.tv_nsec) / 1e9;
    printf("Primos encontrados: %lld\n", t_primos);
    printf("Suma de primos: %lld\n", sum_primos);
    printf("Tiempo con %d hilos: %.4f s\n", nh, tiempo);
    pthread_mutex_destroy(&mtx);
    free(nums);

    return 0;
}