#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <errno.h>

int main(void)
{
    pid_t hijos[3];
    int creados = 0;
    int resultado = EXIT_SUCCESS;

    /* Evita que la salida quede pendiente en un búfer. */
    setbuf(stdout, NULL);

    printf("Padre: PID = %ld\n", (long)getpid());

    for (int i = 0; i < 3; i++)
    {
        pid_t pid = fork();

        if (pid == -1)
        {
            perror("Error al crear un hijo");
            resultado = EXIT_FAILURE;
            break;
        }

        if (pid == 0)
        {
            /* Cada hijo utiliza una semilla diferente. */
            srand((unsigned int)time(NULL) ^ (unsigned int)getpid());

            int segundos = rand() % 5 + 1;
            int codigo = (i + 1) * 10;

            printf("Hijo %d: PID = %ld, espera = %d segundos\n",
                   i + 1, (long)getpid(), segundos);

            sleep(segundos);

            printf("Hijo %d: termina con código %d\n",
                   i + 1, codigo);

            _exit(codigo);
        }

        /* Solo el padre llega aquí. */
        hijos[creados] = pid;
        creados++;
    }

    printf("Padre: recogerá los resultados en orden de creación.\n");

    for (int i = 0; i < creados; i++)
    {
        int estado;
        pid_t recibido;

        /* Reintenta si una señal interrumpe la espera. */
        do
        {
            recibido = waitpid(hijos[i], &estado, 0);
        }
        while (recibido == -1 && errno == EINTR);

        if (recibido == -1)
        {
            perror("Error al esperar al hijo");
            resultado = EXIT_FAILURE;
            continue;
        }

        if (WIFEXITED(estado))
        {
            printf("Padre: recoge hijo %d, PID = %ld, código = %d\n",
                   i + 1,
                   (long)recibido,
                   WEXITSTATUS(estado));
        }
        else if (WIFSIGNALED(estado))
        {
            printf("Padre: hijo %d terminó por la señal %d\n",
                   i + 1, WTERMSIG(estado));

            resultado = EXIT_FAILURE;
        }
    }

    printf("Padre: finalizado.\n");

    return resultado;
}


/* Para compilar "gcc -Wall -Wextra -std=c11 1.c -o 1"*/
