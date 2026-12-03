#include "../src/dictionary.h"
#include <assert.h> 
#include <stdlib.h> 
#include <string.h> 

int main(void) {
    FILE *input = fopen("tests/fixtures/small_states.csv", "r");
    if (input == NULL) {
        fputs("Could not open the sample dictionary.\n", stderr);
        return EXIT_FAILURE;
    }

    Dictionary dictionary;
    int loaded = dictionary_load(input, &dictionary);
    fclose(input); 

    if (!loaded) {return EXIT_FAILURE;}

    assert(dictionary.variable_count == 4); 

    const Variable *variable = &dictionary.variables[2];
    assert(strcmp(variable->name, "C") == 0); 
    assert(variable->state_count == 3);
    assert(strcmp(variable->states[0], "low") == 0);
    assert(strcmp(variable->states[1], "medium") == 0);
    assert(strcmp(variable->states[2], "high") == 0);

    puts("Dictionary loader test passed.");
    return EXIT_SUCCESS;
}