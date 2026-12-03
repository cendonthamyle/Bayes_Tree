#include "csv.h" 
#include <limits.h>
#include <string.h> 

CsvStatus csv_read_record(
    FILE *input,
    char *buffer,
    size_t buffer_size,
    char **fields,
    size_t max_fields,
    size_t *field_count
) {
    *field_count = 0; 

    if (buffer_size < 2 || buffer_size > INT_MAX || max_fields == 0){
        return CSV_LIMIT;
    }

    if (fgets(buffer, (int)buffer_size, input) == NULL){
        return ferror(input) ? CSV_IO_ERROR : CSV_END;
    }

    char *newline = strchr(buffer, '\n'); 
    if (newline != NULL){
        *newline = '\0';
        if (newline > buffer && newline[-1] == '\r') {
            newline[-1] = '\0'; 
        }
    } else{
        int next = fgetc(input);
        if (next != EOF){return CSV_LIMIT;}
        
        if (ferror(input)){return CSV_IO_ERROR;}
    }

    size_t count = 1;
    fields[0] = buffer;

    for (char *p = buffer; *p != '\0'; ++p){
        if (*p == '"'){return CSV_INVALID;}

        if (*p == ',') {
            if (count == max_fields){return CSV_LIMIT;}

            *p = '\0';
            fields[count++] = p + 1;
        }
    }

    *field_count = count;
    return CSV_OK;
}