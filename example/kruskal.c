#include "kruskal.h"

#include <stdlib.h>

static int comparar_pesos(const void *a, const void *b)
{
    const Aresta *primeira = a;
    const Aresta *segunda = b;
    return (primeira->peso > segunda->peso)
         - (primeira->peso < segunda->peso);
}

static size_t encontrar_raiz(size_t pai[], size_t vertice)
{
    if (pai[vertice] != vertice)
        pai[vertice] = encontrar_raiz(pai, pai[vertice]);
    return pai[vertice];
}

size_t kruskal(Aresta arestas[], size_t quantidade, size_t vertices)
{
    size_t pai[26];
    for (size_t i = 0; i < vertices; ++i)
        pai[i] = i;

    qsort(arestas, quantidade, sizeof arestas[0], comparar_pesos);

    size_t examinadas = 0;
    size_t aceitas = 0;
    while (examinadas < quantidade && aceitas < vertices - 1) {
        Aresta *aresta = &arestas[examinadas++];
        size_t origem = encontrar_raiz(pai, (size_t)(aresta->origem - 'A'));
        size_t destino = encontrar_raiz(pai, (size_t)(aresta->destino - 'A'));

        aresta->aceita = origem != destino;
        if (aresta->aceita) {
            pai[destino] = origem;
            ++aceitas;
        }
    }

    return examinadas;
}
