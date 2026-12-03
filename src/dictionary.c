#include "dictionary.h"
#include "csv.h"
#include <string.h> 

int dictionary_load(FILE *input, Dictionary *dictionary){
    char buffer[256]; 
    char *fields[4]; 
    size_t field_count;
    size_t variable_count = 0;
    Variable *current = NULL;

    dictionary->variable_count = 0;

    CsvStatus status = 
        csv_read_record(input, buffer, sizeof buffer, fields, 4, &field_count);
    
        if (status != CSV_OK || field_count != 4){
        fputs("Could not read the dictionary header.\n", stderr);
        return 0;
    }

    while ((
        status = csv_read_record(input, buffer, sizeof buffer,fields, 4, &field_count
        ))== CSV_OK){
        if (field_count != 4){
            fputs("Expected four dictionary fields.\n", stderr);
            return 0;
        }

        const char *name = fields[1];
        const char *label = fields[3];

        if (strlen(name) >= DICTIONARY_TEXT_SIZE ||
            strlen(label) >= DICTIONARY_TEXT_SIZE) {
            fputs("Dictionary name or label is too long.\n", stderr);
            return 0;
        }

        if (strcmp(fields[2], "0") == 0){
            if (variable_count == DICTIONARY_MAX_VARIABLES){
                fputs("Too many variables.\n", stderr);
                return 0;
            }

            current = &dictionary->variables[variable_count];
            ++variable_count;
            strcpy(current->name, name);
            current->state_count = 0;
        }

        if (current == NULL || current->state_count == DICTIONARY_MAX_STATES){
            fputs("Could not add the state to the dictionary.\n", stderr);
            return 0;
        }

        strcpy(current->states[current->state_count], label);
        ++current->state_count;
    }

    if (status != CSV_END || variable_count == 0){
        fputs("Could not load the dictionary.\n", stderr);
        return 0;
    }

    dictionary->variable_count = variable_count;
    return 1;
}