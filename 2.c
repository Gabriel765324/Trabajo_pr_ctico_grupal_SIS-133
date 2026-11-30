#include "stdio.h"
#include "math.h"
#include "unistd.h"
#include "sys/types.h"
#include "sys/wait.h"
#include "sys/mman.h"
#include "pthread.h"
#include "stdlib.h"
#include "semaphore.h"

int main(){
    //fd[0] read
    //f[1] write
    int padre_hijo[2]; //La tuberia padre hijo envia del padre al hijo los numeros creados                                         //keys for the pipe//file descriptros
    int hijo_padre[2]; //La tuberia hijo padre envia el promedio al padre
    int numeros[10];
    if(pipe(padre_hijo)==-1){
        printf("Un error ocurrio cuando se abrio el pipe");
    }
    if(pipe(hijo_padre)==-1){
        printf("Un error ocurrio cuando se abrio el pipe");
    }
    int id=fork();
    
    if(id==-1){
        printf("Un error ocurrio con el fork\n");
        return 2;
    }
    
    if(id==0){
        close(hijo_padre[0]); //cerramos lectura
        close(padre_hijo[1]); //cerramos escritura
        int suma=0;
        for(int i=0; i<10; i++){
            if(read(padre_hijo[0],&numeros[i],sizeof(numeros[i]))==-1){
                printf("Un error ocurrio al leer\n");
            }
            suma+=numeros[i];
        }
        close(padre_hijo[0]); //cerramos lectura

        double promedio=suma/10.0;
        write(hijo_padre[1], &promedio, sizeof(double));
        close(hijo_padre[1]);

    }else{
        close(padre_hijo[0]);
        close(hijo_padre[1]);
        for(int i=0; i<10; i++){
            numeros[i]=i+1;
        }
        for(int i=0; i<10; i++){
            write(padre_hijo[1], &numeros[i], sizeof(numeros[i]));
            printf("%d ", numeros[i]);
        }
        printf("\n");
        close(padre_hijo[1]);

        double promedio;
        read(hijo_padre[0],&promedio, sizeof(double));
        
        printf("El promedio es %f: \n", promedio);
        close(hijo_padre[0]);
    }
    return 0;

}