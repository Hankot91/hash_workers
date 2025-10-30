#include "hash_utils.h"
#include <stdio.h>

// Hash tipo DJB2
unsigned int calcular_hash(const char *texto) {
    unsigned int hash = 5381;
    int c;
    while ((c = *texto++))
        hash = ((hash << 5) + hash) + c;
    return hash;
}

// Verifica si el hash tiene N ceros al final (en decimal)
int cumple_condicion_hash(unsigned int hash, int ceros) {
    unsigned int divisor = 1;
    for (int i = 0; i < ceros; i++) divisor *= 10;
    return (hash % divisor == 0);
}



