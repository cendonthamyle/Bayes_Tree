#include "mutual_info.h"
#include <math.h>

double mutual_information(
    const Dictionary *dictionary,
    const unsigned char values[],
    size_t row_count,
    size_t u,
    size_t v
){
    if (row_count == 0 ||
        u >= dictionary->variable_count ||
        v >= dictionary->variable_count
    ){
        return 0.0;
    }

    size_t var_count = dictionary->variable_count;
    size_t states_u = dictionary->variables[u].state_count;
    size_t states_v = dictionary->variables[v].state_count;

    size_t joint[DICTIONARY_MAX_STATES][DICTIONARY_MAX_STATES] = {0};
    size_t marginal_u[DICTIONARY_MAX_STATES] = {0};
    size_t marginal_v[DICTIONARY_MAX_STATES] = {0};

    for (size_t row = 0; row < row_count; ++row){
        unsigned char su = values[row * var_count + u];
        unsigned char sv = values[row * var_count + v];

        if (su < states_u && sv < states_v){
            ++joint[su][sv];
            ++marginal_u[su];
            ++marginal_v[sv];
        }
    }

    double total = (double)row_count;
    double mi = 0.0;

    for (size_t su = 0; su < states_u; ++su){
        if (marginal_u[su] == 0) {
            continue;
        }
        double p_u = (double)marginal_u[su] / total;

        for (size_t sv = 0; sv < states_v; ++sv) {
            if (joint[su][sv] == 0) {
                continue;
            }
            double p_v = (double)marginal_v[sv] / total;
            double p_uv = (double)joint[su][sv] / total;
            mi += p_uv * log(p_uv / (p_u * p_v));
        }
    }

    return mi < 0.0 ? 0.0 : mi;
}