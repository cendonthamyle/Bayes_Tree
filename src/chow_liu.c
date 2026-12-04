#include "chow_liu.h"
#include "mutual_info.h"

size_t chow_liu_build(
    const Dictionary *dictionary,
    const unsigned char values[],
    size_t row_count,
    ChowLiuEdge edges[]
){
    if (dictionary == NULL || values == NULL || edges == NULL){
        return 0;
    }

    size_t n = dictionary->variable_count;
    if (n <= 1 || n > DICTIONARY_MAX_VARIABLES){
        return 0;
    }

    unsigned char in_tree[DICTIONARY_MAX_VARIABLES] = {0};
    double best_weight[DICTIONARY_MAX_VARIABLES] = {0.0};
    size_t best_parent[DICTIONARY_MAX_VARIABLES] = {0};

    in_tree[0] = 1;
    for (size_t v = 1; v < n; ++v){
        best_weight[v] = mutual_information(dictionary, values, row_count, 0, v);
        best_parent[v] = 0;
    }

    size_t edge_count = 0;

    for (size_t step = 1; step < n; ++step){
        int has_candidate = 0;
        size_t next_u = 0;
        double max_weight = 0.0;

        for (size_t i = 0; i < n; ++i) {
            if (!in_tree[i] && (!has_candidate || best_weight[i] > max_weight)){
                has_candidate = 1;
                next_u = i;
                max_weight = best_weight[i];
            }
        }

        if (!has_candidate){break;}

        edges[edge_count].parent = best_parent[next_u];
        edges[edge_count].child = next_u;
        edges[edge_count].weight = best_weight[next_u];
        ++edge_count;

        in_tree[next_u] = 1;

        for (size_t v = 0; v < n; ++v){
            if (!in_tree[v]){
                double w = mutual_information(dictionary, values, row_count, next_u, v);
                if (w > best_weight[v]){
                    best_weight[v] = w;
                    best_parent[v] = next_u;
                }
            }
        }
    }

    return edge_count;
}