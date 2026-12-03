#include "../src/sample.h" 
#include <assert.h> 
#include <stdlib.h>  

int main(void){
    FILE *input = fopen("tests/fixtures/small_states.csv", "r");
    if (input == NULL){
        fputs("Could not open the sample dictionary.\n", stderr);
        return EXIT_FAILURE;
    }

    Dictionary dictionary;
    int loaded = dictionary_load(input, &dictionary);
    fclose(input);
    if (!loaded){return EXIT_FAILURE;}

    input = tmpfile();
    if (input == NULL){
        fputs("Could not create a temporary sample file.\n", stderr);
        return EXIT_FAILURE;
    }

    if (fputs("C,A,D,B\n", input) == EOF || fseek(input, 0, SEEK_SET) != 0){
        fputs("Could not prepare the sample header.\n", stderr);
        fclose(input);
        return EXIT_FAILURE;
    }

    size_t column_to_variable[DICTIONARY_MAX_VARIABLES];
    int mapped = sample_read_header(input, &dictionary, column_to_variable);
    fclose(input);
    if (!mapped){return EXIT_FAILURE;}

    assert(column_to_variable[0] == 2);
    assert(column_to_variable[1] == 0);
    assert(column_to_variable[2] == 3);
    assert(column_to_variable[3] == 1);

    puts("Reordered sample header test passed.");
    return EXIT_SUCCESS;
}