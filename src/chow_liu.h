#ifndef BAYES_TREE_CHOW_LIU_H
#define BAYES_TREE_CHOW_LIU_H

#include "dictionary.h"
#include <stddef.h>

typedef struct{
    size_t parent;
    size_t child;
    double weight;
} ChowLiuEdge;

size_t chow_liu_build(
    const Dictionary *dictionary,
    const unsigned char values[],
    size_t row_count,
    ChowLiuEdge edges[]
);

#endif