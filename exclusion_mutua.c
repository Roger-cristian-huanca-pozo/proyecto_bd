#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int counter = 0; // Variable compartida
pthread_mutex_t lock; // Mutex para exclusion mutua

void *increment(void *arg) {
    for (int i = 0; i < 100000; i++) {
        pthread_mutex_lock(&lock); // Bloquear mutex
        printf("Hilo %ld adquirió el lock.\n", (long)arg); // Imprimir mensaje de adquisición
        counter++; // Sección critica
        printf("Hilo %ld incrementó el contador a: %d\n", (long)arg, counter); // Imprimir el contador actualizado
        pthread_mutex_unlock(&lock); // Desbloquear mutex
        printf("Hilo %ld liberó el lock.\n", (long)arg); // Imprimir mensaje de liberación
    }
    return NULL;
}

int main() {
    pthread_t threads[2];
    pthread_mutex_init(&lock, NULL); // Inicializar mutex

    for (long i = 0; i < 2; i++) {
        pthread_create(&threads[i], NULL, increment, (void *)i); // Crear hilos
    }

    // Esperar a que los hilos terminen
    for (int i = 0; i < 2; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock); // Destruir mutex
    printf("Valor final del contador: %d\n", counter);
    return 0;
}