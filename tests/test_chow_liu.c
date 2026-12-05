#include "../src/chow_liu.h"
#include "../src/mutual_info.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static int has_edge(const ChowLiuEdge edges[], size_t count, size_t a, size_t b){
    for (size_t i = 0; i < count; ++i){
        if ((edges[i].parent == a && edges[i].child == b) ||
            (edges[i].parent == b && edges[i].child == a)) {
            return 1;
        }
    }
    return 0;
}

int main(void){
    Dictionary single = {0};
    single.variable_count = 1;
    single.variables[0].state_count = 2;
    unsigned char single_values[2] = {0, 1};
    ChowLiuEdge single_edges[DICTIONARY_MAX_VARIABLES];
    assert(chow_liu_build(&single, single_values, 2, single_edges) == 0);

    Dictionary chain = {0};
    chain.variable_count = 3;
    chain.variables[0].state_count = 2; 
    chain.variables[1].state_count = 2; 
    chain.variables[2].state_count = 2; 

    unsigned char chain_values[8 * 3] = {
        1, 0, 0,
        0, 0, 0,
        0, 0, 0,
        0, 0, 0,
        1, 1, 0,
        1, 1, 1,
        1, 1, 1,
        1, 1, 1
    };

    ChowLiuEdge edges[DICTIONARY_MAX_VARIABLES];
    size_t count = chow_liu_build(&chain, chain_values, 8, edges);
    assert(count == 2);
    assert(has_edge(edges, count, 0, 1));
    assert(has_edge(edges, count, 1, 2));
    assert(!has_edge(edges, count, 0, 2));

    double mi_ab = mutual_information(&chain, chain_values, 8, 0, 1);
    double mi_bc = mutual_information(&chain, chain_values, 8, 1, 2);
    assert(fabs((edges[0].weight + edges[1].weight) - (mi_ab + mi_bc)) <= 1e-12);
    double mi_ac = mutual_information(&chain, chain_values, 8, 0, 2);

    double weight_ab_bc = mi_ab + mi_bc;
    double weight_ab_ac = mi_ab + mi_ac;
    double weight_ac_bc = mi_ac + mi_bc;

    double optimal_weight = fmax(weight_ab_bc, fmax(weight_ab_ac, weight_ac_bc));
    double actual_weight = edges[0].weight + edges[1].weight;

    assert(fabs(actual_weight - optimal_weight) <= 1e-12);

    ChowLiuTreeInfo tree;
    chow_liu_describe_tree(edges, count, &tree);

    assert(tree.degree[0] == 1 && tree.neighbors[0][0] == 1);
    assert(tree.degree[1] == 2);
    assert((tree.neighbors[1][0] ==
        0 && tree.neighbors[1][1] == 2) 
        || (tree.neighbors[1][0] == 2 && tree.neighbors[1][1] == 0));
    assert(tree.degree[2] == 1 && tree.neighbors[2][0] == 1);
    assert(fabs(tree.total_weight - optimal_weight) <= 1e-12);

    Dictionary indep = {0};
    indep.variable_count = 3;
    indep.variables[0].state_count = 2;
    indep.variables[1].state_count = 2;
    indep.variables[2].state_count = 2;

    unsigned char indep_values[8 * 3] = {
        0, 0, 0,
        0, 0, 1,
        0, 1, 0,
        0, 1, 1,
        1, 0, 0,
        1, 0, 1,
        1, 1, 0,
        1, 1, 1
    };

    ChowLiuCandidate candidates[CHOW_LIU_MAX_PAIRS];
    size_t candidate_count =
        chow_liu_candidates(&indep, indep_values, 8, candidates);

    assert(candidate_count == 3);
    assert(candidates[0].u == 0 && candidates[0].v == 1);
    assert(candidates[1].u == 0 && candidates[1].v == 2);
    assert(candidates[2].u == 1 && candidates[2].v == 2);

    count = chow_liu_build(&indep, indep_values, 8, edges);
    assert(count == 2);
    assert(has_edge(edges, count, 0, 1));
    assert(has_edge(edges, count, 0, 2));
    assert(!has_edge(edges, count, 1, 2));

    puts("Chow-Liu test passed.");
    return EXIT_SUCCESS;
}