#ifndef BAYES_TREE_CHOW_LIU_H
#define BAYES_TREE_CHOW_LIU_H
#define CHOW_LIU_NO_PARENT DICTIONARY_MAX_VARIABLES

#include "dictionary.h"
#include <stddef.h>

typedef struct{
    size_t parent;
    size_t child;
    double weight;
} ChowLiuEdge;

typedef struct{
    size_t root;
    size_t parent_by_node[DICTIONARY_MAX_VARIABLES];
    size_t edge_count;
    ChowLiuEdge edges[DICTIONARY_MAX_VARIABLES - 1];
} ChowLiuDirectedTree;

#define CHOW_LIU_MAX_PAIRS \
    (DICTIONARY_MAX_VARIABLES * (DICTIONARY_MAX_VARIABLES - 1) / 2)

typedef struct{
    size_t u;
    size_t v;
    double weight;
} ChowLiuCandidate;

size_t chow_liu_candidates(
    const Dictionary *dictionary,
    const unsigned char values[],
    size_t row_count,
    ChowLiuCandidate candidates[]
);

size_t chow_liu_build(
    const Dictionary *dictionary,
    const unsigned char values[],
    size_t row_count,
    ChowLiuEdge edges[]
);

typedef struct{
    size_t degree[DICTIONARY_MAX_VARIABLES];
    size_t neighbors[DICTIONARY_MAX_VARIABLES][DICTIONARY_MAX_VARIABLES];
    size_t neighbor_edge_indices[DICTIONARY_MAX_VARIABLES][DICTIONARY_MAX_VARIABLES];
    double total_weight;
} ChowLiuTreeInfo;

void chow_liu_describe_tree(
    const ChowLiuEdge edges[],
    size_t edge_count,
    ChowLiuTreeInfo *info
);

int chow_liu_orient_tree(
    const ChowLiuTreeInfo *tree,
    const ChowLiuEdge edges[],
    size_t edge_count,
    size_t variable_count,
    size_t root,
    ChowLiuDirectedTree *directed
);

typedef struct{
    double by_node
        [DICTIONARY_MAX_VARIABLES]
        [DICTIONARY_MAX_STATES]
        [DICTIONARY_MAX_STATES];
} ChowLiuProbabilities;

void chow_liu_estimate_probabilities(
    const Dictionary *dictionary,
    const unsigned char values[],
    size_t row_count,
    const ChowLiuDirectedTree *directed,
    ChowLiuProbabilities *probabilities
);

#endif