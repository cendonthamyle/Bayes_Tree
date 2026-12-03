#include "../src/csv.h" 
#include <assert.h> 
#include <stdlib.h> 
#include <string.h> 

int main(void){
    FILE *input = tmpfile();
    if (input == NULL){
        fputs("Could not create the temporary CSV file.\n", stderr);
        return EXIT_FAILURE;
    }

    if (fputs("A,B,C\r\n0,,low", input) == EOF ||
        fseek(input, 0, SEEK_SET) != 0
    ){
        fputs("Could not prepare the CSV test input.\n", stderr);
        fclose(input);
        return EXIT_FAILURE;
    }

    char buffer[32];
    char *fields[3]; 
    size_t count;

    CsvStatus status = 
        csv_read_record(input, buffer, sizeof buffer,fields, 3, &count);

    assert(status == CSV_OK); 
    assert(count == 3); 
    assert(strcmp(fields[0], "A") == 0);
    assert(strcmp(fields[1], "B") == 0);
    assert(strcmp(fields[2], "C") == 0);

    status = csv_read_record(input, buffer, sizeof buffer, fields, 3, &count);
    assert(status == CSV_OK); 
    assert(count == 3);
    assert(strcmp(fields[0], "0") == 0);
    assert(strcmp(fields[1], "") == 0); 
    assert(strcmp(fields[2], "low") == 0);

    status = csv_read_record(input, buffer, sizeof buffer, fields, 3, &count);
    assert(status == CSV_END); 
    assert(count == 0);

    fclose(input); 
    puts("CSV reader test passed.");
    return EXIT_SUCCESS;
}