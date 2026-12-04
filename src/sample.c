#include "sample.h" 
#include "csv.h" 
#include <string.h> 

int sample_read_header(
    FILE *input, 
    const Dictionary *dictionary,
    size_t column_to_variable[]
){
    char buffer[DICTIONARY_MAX_VARIABLES * DICTIONARY_TEXT_SIZE + 2];
    char *fields[DICTIONARY_MAX_VARIABLES];
    size_t field_count;
    size_t variable_count = dictionary->variable_count;

    CsvStatus status = 
        csv_read_record(input, buffer, sizeof buffer, fields, DICTIONARY_MAX_VARIABLES, &field_count);

    if (status != CSV_OK || field_count != variable_count){
        fputs("Sample header must contain one column per dictionary variable.\n", stderr);
        return 0;
    }

    int seen[DICTIONARY_MAX_VARIABLES] = {0};

    for (size_t column = 0; column < field_count; ++column){
        size_t variable = 0;

        while (variable < variable_count &&
               strcmp(fields[column], dictionary->variables[variable].name) != 0){
            ++variable;
        }

        if (variable == variable_count){
            fprintf(stderr, "Unknown sample column '%s'.\n", fields[column]);
            return 0;
        }

        if (seen[variable]){
            fprintf(stderr, "Duplicate sample column '%s'.\n", fields[column]);
            return 0;
        }

        column_to_variable[column] = variable;
        seen[variable] = 1;
    }

    return 1;
}

int sample_load(
    FILE *input, 
    const Dictionary *dictionary,
    unsigned char values[], 
    size_t max_rows, 
    size_t *row_count
){
    size_t column_to_variable[DICTIONARY_MAX_VARIABLES];
    size_t variable_count = dictionary->variable_count;
    *row_count = 0;

    if (!sample_read_header(input, dictionary, column_to_variable)){
        return 0;
    }

    char buffer[DICTIONARY_MAX_VARIABLES * DICTIONARY_TEXT_SIZE + 2];
    char *fields[DICTIONARY_MAX_VARIABLES];
    size_t field_count;
    size_t rows = 0;
    CsvStatus status;

    while (
        (status = 
            csv_read_record(input, buffer, sizeof buffer, fields, DICTIONARY_MAX_VARIABLES, &field_count)
        ) == CSV_OK
    ){
        if (field_count != variable_count || rows == max_rows){
            fprintf(stderr, "Sample record %zu has the wrong field count or exceeds capacity.\n", rows + 2);
            return 0;
        }

        for (size_t column = 0; column < field_count; ++column){
            size_t variable_id = column_to_variable[column];
            const Variable *variable = &dictionary->variables[variable_id];
            size_t state = 0;

            while (state < variable->state_count && strcmp(fields[column], variable->states[state]) != 0){
                ++state;
            }

            if (state == variable->state_count){
                fprintf(stderr, "Sample record %zu has an invalid state for '%s': '%s'.\n", rows + 2, variable->name, fields[column]);
                return 0;
            }

            values[rows * variable_count + variable_id] = (unsigned char)state;
        }
        ++rows;
    }

    if (status != CSV_END){
        fprintf(stderr, "Could not read sample record %zu.\n", rows + 2);
        return 0;
    }

    if (rows == 0){
        fputs("Sample must contain at least one data record.\n", stderr);
        return 0;
    }

    *row_count = rows;
    return 1;
}