#ifndef BAYES_TREE_MUTUAL_INFO_H
#define BAYES_TREE_MUTUAL_INFO_H

#include "dictionary.h"

double mutual_information(
    const Dictionary *dictionary,
    const unsigned char values[],
    size_t row_count,
    size_t u,
    size_t v
);

#endif