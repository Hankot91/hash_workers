#include "worker.h"
#include "hash_utils.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

static void generar_combinacion(char *salida, int n, int longitud) {
    const char letras[] = "abcdefghijklmnopqrstuvwxyz";
    int base = 26;
    for (int i = longitud - 1; i >= 0; i--) {
        salida[i] = letras[n % base];
        n /= base;
    }
    salida[longitud] = '\0';
}

void *worker_func(void *arg) {
    struct WorkerArgs *args = (struct WorkerArgs *)arg;
    char texto[512];
    int len = 26;
    int total = pow(len, args->tam_fragmento);

    for (int i = args->inicio; i < args->fin; i++) {

        pthread_mutex_lock(args->mutex);
        if (*args->encontrado) {
            pthread_mutex_unlock(args->mutex);
            return NULL;
        }
        pthread_mutex_unlock(args->mutex);

        char fragmento[args->tam_fragmento + 1];
        generar_combinacion(fragmento, i, args->tam_fragmento);

        strcpy(texto, args->texto_base);
        char *pos = strstr(texto, "???");
        if (pos) strncpy(pos, fragmento, args->tam_fragmento);

        unsigned int hash = calcular_hash(texto);

        if (cumple_condicion_hash(hash, args->ceros_requeridos)) {
            pthread_mutex_lock(args->mutex);
            if (!*args->encontrado) {
                *args->encontrado = 1;
                printf("\n✅ Worker %d encontró coincidencia:\n", args->id);
                printf("   Texto: %s\n   Hash: %u\n", texto, hash);
            }
            pthread_mutex_unlock(args->mutex);
            return NULL;
        }
    }

    printf("Worker %d terminó sin coincidencias.\n", args->id);
    return NULL;
}
