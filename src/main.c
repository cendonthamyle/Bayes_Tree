#include "chow_liu.h"
#include "sample.h"
#include <stdlib.h>
#include <string.h>

#define MAX_SAMPLE_ROWS 5000

static void print_probabilities(
    const Dictionary *dictionary,
    const ChowLiuDirectedTree *directed,
    const ChowLiuProbabilities *probabilities
){
    printf("\nVariable\tState\tParent\tParent state\tProbability\n");

    for (size_t node = 0; node < dictionary->variable_count; ++node){
        const Variable *variable = &dictionary->variables[node];
        size_t parent_id = directed->parent_by_node[node];

        if (parent_id == CHOW_LIU_NO_PARENT){
            for (size_t state = 0; state < variable->state_count; ++state){
                double probability = probabilities->by_node[node][0][state];

                printf("%s\t%s\t\t\t%.6f\n",
                       variable->name,
                       variable->states[state],
                       probability);
            }
            continue;
        }

        const Variable *parent = &dictionary->variables[parent_id];

        for (size_t parent_state = 0;
             parent_state < parent->state_count;
             ++parent_state){
            for (size_t state = 0; state < variable->state_count; ++state){
                double probability =
                    probabilities->by_node[node][parent_state][state];

                printf("%s\t%s\t%s\t%s\t%.6f\n",
                       variable->name,
                       variable->states[state],
                       parent->name,
                       parent->states[parent_state],
                       probability);
            }
        }
    }
}

int main(int argc, char *argv[]){
    if (argc != 3 && (argc != 5 || strcmp(argv[3], "--root") != 0)){
        fprintf(stderr,
                "Usage: %s <sample.csv> <dictionary.csv> [--root <variable>]\n",
                argv[0]);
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

    size_t root = 0;

    if (argc == 5) {
        const char *root_name = argv[4];

        while (root < dictionary.variable_count &&
            strcmp(dictionary.variables[root].name, root_name) != 0){
            ++root;
        }

        if (root == dictionary.variable_count){
            fprintf(stderr, "Unknown root variable: %s\n", root_name);
            return EXIT_FAILURE;
        }
    }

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

    ChowLiuDirectedTree directed;
    if (!chow_liu_orient_tree(
            &tree, edges, edge_count, dictionary.variable_count, root, &directed)){
        fprintf(stderr, "Could not orient the Chow-Liu tree.\n");
        return EXIT_FAILURE;
    }

    ChowLiuProbabilities probabilities;
    chow_liu_estimate_probabilities(
        &dictionary, values, row_count, &directed, &probabilities
    );

    printf("Loaded %zu records and %zu variables.\n", row_count, dictionary.variable_count);
    printf("Selected root: %s\n", dictionary.variables[directed.root].name);    printf("Directed Chow-Liu tree (%zu edges):\n", directed.edge_count);
    for (size_t i = 0; i < directed.edge_count; ++i){
        const ChowLiuEdge *edge = &directed.edges[i];

        printf(
            "  %s -> %s (MI = %.6f)\n",
            dictionary.variables[edge->parent].name,
            dictionary.variables[edge->child].name,
            edge->weight
        );
    }
    printf("Tree weight (sum of edge MI): %.6f bits\n", tree.total_weight);

    print_probabilities(&dictionary, &directed, &probabilities);

    return EXIT_SUCCESS;
}