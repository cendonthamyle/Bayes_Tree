#ifndef KRUSKAL_H
#define KRUSKAL_H

#include <stddef.h>

typedef struct {
    char origem;
    char destino;
    int peso;
    int aceita;
} Aresta;

size_t kruskal(Aresta arestas[], size_t quantidade, size_t vertices);

#endif
