#include "chow_liu.h"
#include "sample.h"
#include <stdlib.h>

#define MAX_SAMPLE_ROWS 5000

int main(int argc, char *argv[]){
    if (argc != 3){
        fprintf(stderr, "Usage: %s <sample.csv> <dictionary.csv>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *input = fopen(argv[2], "r");
    if (input == NULL){
        perror(argv[2]);
        return EXIT_FAILURE;
    }

    Dictionary dictionary;
    int loaded = dictionary_load(input, &dictionary);
    fclose(input);
    if (!loaded){return EXIT_FAILURE;}

    input = fopen(argv[1], "r");
    if (input == NULL){
        perror(argv[1]);
        return EXIT_FAILURE;
    }

    static unsigned char values[MAX_SAMPLE_ROWS * DICTIONARY_MAX_VARIABLES];
    size_t row_count;
    loaded = sample_load(input, &dictionary, values, MAX_SAMPLE_ROWS, &row_count);
    fclose(input);
    if (!loaded){return EXIT_FAILURE;}

    ChowLiuEdge edges[DICTIONARY_MAX_VARIABLES];
    size_t edge_count = chow_liu_build(&dictionary, values, row_count, edges);

    ChowLiuTreeInfo tree;
    chow_liu_describe_tree(edges, edge_count, &tree);

    printf("Loaded %zu records and %zu variables.\n", row_count, dictionary.variable_count);
    printf("Chow-Liu tree (%zu edges):\n", edge_count);
    for (size_t i = 0; i < edge_count; ++i){
        printf(
            "  %s -- %s (MI = %.6f)\n",
            dictionary.variables[edges[i].parent].name,
            dictionary.variables[edges[i].child].name,
            edges[i].weight
        );
    }
    printf("Tree weight (sum of edge MI): %.6f bits\n", tree.total_weight);
    
    return EXIT_SUCCESS;
}