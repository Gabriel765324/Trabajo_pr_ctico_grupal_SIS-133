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
    pid_t PID = fork();
    if(PID == 0){
        PID = fork();
        if(PID == 0){
            char* Argumentos[] = {"ls", "-l", NULL};
            execvp(Argumentos[0], Argumentos);
            return 0;
        }
        PID = fork();
        if(PID == 0){
            char* Argumentos[] = {"touch", "texto.txt", NULL};
            execvp(Argumentos[0], Argumentos);
            return 0;
        }
        char* Argumentos[] = {"cat", "5.c", NULL};
        execvp(Argumentos[0], Argumentos);
        return 0;
    }
    printf("Proceso 1.\n");
    wait(NULL);
    return 0;
}