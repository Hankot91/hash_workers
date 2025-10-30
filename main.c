#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <math.h>
#include "worker.h"
#include "hash_utils.h"

#define NUM_WORKERS 5

char *leer_archivo(const char *nombre) {
    FILE *archivo = fopen(nombre, "r");
    if (!archivo) {
        perror("Error al abrir el archivo");
        exit(1);
    }

    fseek(archivo, 0, SEEK_END);
    long tam = ftell(archivo);
    rewind(archivo);

    char *contenido = malloc(tam + 1);
    fread(contenido, 1, tam, archivo);
    contenido[tam] = '\0';
    fclose(archivo);
    return contenido;
}

int contar_signos_interrogacion(const char *texto) {
    const char *p = strstr(texto, "?");
    if (!p) return 0;
    int count = 0;
    while (*p == '?') {
        count++;
        p++;
    }
    return count;
}

int main(int argc, char *argv[]) {
    // 🔹 Leer cantidad de ceros desde argumentos
    int ceros_requeridos = 2; // valor por defecto
    if (argc > 1) {
        ceros_requeridos = atoi(argv[1]);
        if (ceros_requeridos < 1) {
            printf("⚠️ Valor inválido de ceros (%d). Usando 1 por defecto.\n", ceros_requeridos);
            ceros_requeridos = 1;
        }
    }

    char *texto_base = leer_archivo("archivo.txt");

    printf("Texto base: %s\n", texto_base);
    unsigned int hash_base = calcular_hash(texto_base);
    printf("Hash base: %u\n", hash_base);

    int tam_fragmento = contar_signos_interrogacion(texto_base);
    if (tam_fragmento == 0) {
        printf("No se encontraron signos de interrogación consecutivos.\n");
        free(texto_base);
        return 0;
    }

    int total_combinaciones = pow(26, tam_fragmento);
    int combinaciones_por_worker = total_combinaciones / NUM_WORKERS;

    printf("\nFragmento de longitud: %d (total combinaciones: %d)\n", tam_fragmento, total_combinaciones);
    printf("Buscando hash que termine con %d ceros...\n", ceros_requeridos);

    pthread_t threads[NUM_WORKERS];
    struct WorkerArgs args[NUM_WORKERS];
    int encontrado = 0;
    pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

    for (int i = 0; i < NUM_WORKERS; i++) {
        args[i].texto_base = texto_base;
        args[i].id = i + 1;
        args[i].ceros_requeridos = ceros_requeridos; // 👈 parámetro dinámico
        args[i].encontrado = &encontrado;
        args[i].mutex = &mutex;
        args[i].tam_fragmento = tam_fragmento;
        args[i].inicio = i * combinaciones_por_worker;
        args[i].fin = (i + 1) * combinaciones_por_worker;
        pthread_create(&threads[i], NULL, worker_func, &args[i]);
    }

    for (int i = 0; i < NUM_WORKERS; i++) {
        pthread_join(threads[i], NULL);
    }
    printf("\n🔚 Búsqueda finalizada.\n");
    free(texto_base);
    return 0;
}
