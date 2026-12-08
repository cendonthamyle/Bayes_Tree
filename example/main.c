#include "kruskal.h"

#include <stdio.h>
#include <stdlib.h>

#define MAX_ARESTAS 325

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Uso: %s entrada.txt\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *entrada = fopen(argv[1], "r");
    if (!entrada) {
        perror(argv[1]);
        return EXIT_FAILURE;
    }

    size_t vertices, quantidade;
    if (fscanf(entrada, "%zu %zu", &vertices, &quantidade) != 2 ||
        vertices < 1 || vertices > 26 || quantidade > MAX_ARESTAS) {
        fprintf(stderr, "Quantidade de vértices ou arestas inválida.\n");
        fclose(entrada);
        return EXIT_FAILURE;
    }

    Aresta arestas[MAX_ARESTAS] = {0};
    for (size_t i = 0; i < quantidade; ++i) {
        Aresta *aresta = &arestas[i];
        if (fscanf(entrada, " %c %c %d", &aresta->origem, &aresta->destino,
                   &aresta->peso) != 3 ||
            aresta->origem < 'A' || aresta->origem >= 'A' + (int)vertices ||
            aresta->destino < 'A' || aresta->destino >= 'A' + (int)vertices) {
            fprintf(stderr, "Aresta inválida na linha %zu.\n", i + 2);
            fclose(entrada);
            return EXIT_FAILURE;
        }
    }
    fclose(entrada);

    size_t examinadas = kruskal(arestas, quantidade, vertices);
    size_t aceitas = 0;
    long long total = 0;

    printf("window.dadosKruskal = {vertices: %zu, passos: [\n", vertices);
    for (size_t i = 0; i < examinadas; ++i) {
        Aresta aresta = arestas[i];
        printf("  {origem: '%c', destino: '%c', peso: %d, aceita: %s},\n",
               aresta.origem, aresta.destino, aresta.peso,
               aresta.aceita ? "true" : "false");
        if (aresta.aceita) {
            ++aceitas;
            total += aresta.peso;
        }
    }
    printf("], pesoTotal: %lld, conectada: %s};\n", total,
           aceitas == vertices - 1 ? "true" : "false");
    return fflush(stdout) == EOF ? EXIT_FAILURE : EXIT_SUCCESS;
}
