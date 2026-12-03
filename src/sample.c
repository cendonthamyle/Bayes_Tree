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