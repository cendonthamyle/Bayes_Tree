#ifndef BAYES_TREE_CHOW_LIU_H
#define BAYES_TREE_CHOW_LIU_H

#include "dictionary.h"
#include <stddef.h>

typedef struct{
    size_t parent;
    size_t child;
    double weight;
} ChowLiuEdge;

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
    double total_weight;
} ChowLiuTreeInfo;

void chow_liu_describe_tree(
    const ChowLiuEdge edges[],
    size_t edge_count,
    ChowLiuTreeInfo *info
);

#endif