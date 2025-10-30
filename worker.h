#ifndef WORKER_H
#define WORKER_H

#include <pthread.h>

struct WorkerArgs {
    const char *texto_base;
    int id;
    int ceros_requeridos;
    int *encontrado;
    pthread_mutex_t *mutex;
    int tam_fragmento;
    int inicio;
    int fin;
};

void *worker_func(void *arg);

#endif
