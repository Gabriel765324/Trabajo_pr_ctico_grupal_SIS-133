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
const int n = 10000000;
bool No_hay = true;
pthread_mutex_t M_tex = PTHREAD_MUTEX_INITIALIZER;
typedef struct{
    int Inicio;
    int* Arreglo;
    int Buscar;
} Mandar;
void* Fecha_por_consola(void* Argumento){
    int Segundos = 2;
    while(Segundos <= 20){
        if((int)(clock() / CLOCKS_PER_SEC) >= Segundos){
            system("date");
            Segundos += 2;
        }
    }
}
void* Fecha_por_archivo(void* Argumento){
    int Segundos = 3;
    while(Segundos <= 20){
        if((int)(clock() / CLOCKS_PER_SEC) >= Segundos){
            system("date > Fecha.txt");
            Segundos += 3;
        }
    }
}
void* Buscar(void* Argumento){
    int c = 0;
    for(int i = (*(Mandar*)Argumento).Inicio; (c < (n>>1)); i++){
        if((*(Mandar*)Argumento).Arreglo[i] == (*(Mandar*)Argumento).Buscar){
            printf("El elemento buscado está en la posición %d.\n", i);
            pthread_mutex_lock(&M_tex);
            No_hay = false;
            pthread_mutex_unlock(&M_tex);
        }
        c++;
    }
}
int main(){
    srandom(time(NULL));
    pid_t PID = fork();
    if(PID == 0){
        pthread_t Hilo0, Hilo1;
        pthread_create(&Hilo0, NULL, Fecha_por_consola, NULL);
        pthread_create(&Hilo1, NULL, Fecha_por_archivo, NULL);
        pthread_join(Hilo0, NULL);
        return 0;
    }
    int* Arreglo = malloc(n * sizeof(*Arreglo));
    if(Arreglo == NULL){
        perror("No se pudo reservar memoria para el arreglo.\n");
        return 1;
    }
    for(int i = 0; i < n; i++) Arreglo[i] = random();
    pthread_t Hilo2, Hilo3;
    Mandar Datos0;
    Mandar Datos1;
    printf("Dé el número a buscar.\n");
    Datos0.Inicio = 0;
    Datos1.Inicio = n>>1;
    Datos0.Arreglo = Arreglo;
    Datos1.Arreglo = Arreglo;
    scanf("%d", &Datos0.Buscar);
    Datos1.Buscar = Datos0.Buscar;
    pthread_create(&Hilo2, NULL, Buscar, &Datos0);
    pthread_create(&Hilo3, NULL, Buscar, &Datos1);
    pthread_join(Hilo2, NULL);
    pthread_join(Hilo3, NULL);
    if(No_hay) printf("No se encontró el elemento entre los números generados al azar.\n");
    wait(NULL);
    free(Arreglo);
    wait(NULL);
    return 0;
}