#ifndef BAYES_TREE_SAMPLE_H
#define BAYES_TREE_SAMPLE_H

#include "dictionary.h" 

int sample_read_header(
    FILE *input, 
    const Dictionary *dictionary,
    size_t column_to_variable[]
);

int sample_load(
    FILE *input, 
    const Dictionary *dictionary,
    unsigned char values[], 
    size_t max_rows, 
    size_t *row_count
);

#endif