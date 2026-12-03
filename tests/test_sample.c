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

    assert(dictionary.variable_count == 4);

    input = tmpfile();
    if (input == NULL){
        fputs("Could not create a temporary sample file.\n", stderr);
        return EXIT_FAILURE;
    }

    if (fputs("C,A,D,B\nhigh,0,medium,1\n", input) == EOF || fseek(input, 0, SEEK_SET) != 0){
        fputs("Could not prepare the reordered sample.\n", stderr);
        fclose(input);
        return EXIT_FAILURE;
    }

    unsigned char reordered_values[4];
    size_t reordered_rows;
    loaded = sample_load(input, &dictionary, reordered_values, 1, &reordered_rows);
    fclose(input);
    if (!loaded){return EXIT_FAILURE;}

    assert(reordered_rows == 1);
    assert(reordered_values[0] == 0);
    assert(reordered_values[1] == 1);
    assert(reordered_values[2] == 2);
    assert(reordered_values[3] == 1);

    puts("Reordered sample encoding test passed.");

    input = fopen("tests/fixtures/small.csv", "r");
    if (input == NULL){
        fputs("Could not open the sample CSV.\n", stderr);
        return EXIT_FAILURE;
    }

    unsigned char values[6 * 4];
    size_t row_count;
    loaded = sample_load(input, &dictionary, values, 6, &row_count);
    fclose(input);
    if (!loaded) {return EXIT_FAILURE;}

    assert(row_count == 6);
    assert(values[0 * 4 + 2] == 0);
    assert(values[1 * 4 + 2] == 1);
    assert(values[5 * 4 + 0] == 1); 
    assert(values[5 * 4 + 3] == 2);

    puts("Sample encoding test passed.");
    return EXIT_SUCCESS;
}