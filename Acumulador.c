#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid;
    int i;
    int N = 50;
    int num_hijos = 3;
    int total_procesos = num_hijos + 1;
    int rango = N / total_procesos;

    int pipes[3][2];
    for (i = 0; i < num_hijos; i++) {
        if (pipe(pipes[i]) == -1) {
            perror("pipe failed");
            exit(1);
        }
    }

    // Crear 3 hijos en un bucle
    for (i = 0; i < num_hijos; i++) {
        pid = fork();

        if (pid == 0) {
            // Proceso hijo
            close(pipes[i][0]);

            int inicio = i * rango + 1;
            int fin = (i + 1) * rango;
            int suma = 0;

            for (int j = inicio; j <= fin; j++) {
                suma += j;
            }

            printf("Hijo %d -> PID: %d, PPID: %d, rango: %d-%d, suma parcial: %d\n",
                   i+1, getpid(), getppid(), inicio, fin, suma);

            write(pipes[i][1], &suma, sizeof(suma));
            close(pipes[i][1]);
            exit(0);
        } else if (pid < 0) {
            perror("fork failed");
            exit(1);
        }
    }

    // Proceso padre calcula su parte
    int suma_total = 0;
    int inicio = num_hijos * rango + 1;
    int fin = N;
    for (int j = inicio; j <= fin; j++) {
        suma_total += j;
    }

    printf("Padre -> PID: %d, rango: %d-%d, suma parcial: %d\n",
           getpid(), inicio, fin, suma_total);

    // Recolectar sumas de los hijos
    for (i = 0; i < num_hijos; i++) {
        close(pipes[i][1]);
        int suma_hijo;
        read(pipes[i][0], &suma_hijo, sizeof(suma_hijo));
        suma_total += suma_hijo;
        close(pipes[i][0]);
    }

    // Esperar a que terminen todos los hijos
    for (i = 0; i < num_hijos; i++) {
        wait(NULL);
    }

    printf("Resultado final: La suma acumulada de 1 a %d es: %d\n", N, suma_total);

    return 0;
}
