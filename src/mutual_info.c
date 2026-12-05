#include "mutual_info.h"
#include <math.h>

double mutual_information(
    const Dictionary *dictionary,
    const unsigned char values[],
    size_t row_count,
    size_t u,
    size_t v
){
    if (dictionary == NULL || values == NULL || row_count == 0 ||
        u >= dictionary->variable_count || v >= dictionary->variable_count){
        return 0.0;
    }

    size_t variable_count = dictionary->variable_count;
    size_t states_u = dictionary->variables[u].state_count;
    size_t states_v = dictionary->variables[v].state_count;

    size_t joint[DICTIONARY_MAX_STATES][DICTIONARY_MAX_STATES] = {0};

    for (size_t row = 0; row < row_count; ++row){
        unsigned char state_u = values[row * variable_count + u];
        unsigned char state_v = values[row * variable_count + v];

        ++joint[state_u][state_v];
    }

    double marginal_u[DICTIONARY_MAX_STATES] = {0.0};
    double marginal_v[DICTIONARY_MAX_STATES] = {0.0};
    double total = (double)row_count + (double)(states_u * states_v);

    for (size_t x = 0; x < states_u; ++x){
        for (size_t y = 0; y < states_v; ++y) {
            double probability = ((double)joint[x][y] + 1.0) / total;
            marginal_u[x] += probability;
            marginal_v[y] += probability;
        }
    }

    double information = 0.0;

    for (size_t x = 0; x < states_u; ++x){
        for (size_t y = 0; y < states_v; ++y) {
            double probability = ((double)joint[x][y] + 1.0) / total;
            double independent_probability = marginal_u[x] * marginal_v[y];

            information += probability * log2(probability / independent_probability);
        }
    }

    return information < 0.0 ? 0.0 : information;
}