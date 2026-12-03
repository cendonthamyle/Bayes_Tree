#ifndef BAYES_TREE_CSV_H 
#define BAYES_TREE_CSV_H 

#include <stddef.h>
#include <stdio.h>

typedef enum {
    CSV_OK, 
    CSV_END,
    CSV_INVALID,
    CSV_LIMIT,
    CSV_IO_ERROR
} CsvStatus;

CsvStatus csv_read_record(
    FILE *input,  
    char *buffer, 
    size_t buffer_size,
    char **fields,
    size_t max_fields,
    size_t *field_count
);

#endif 