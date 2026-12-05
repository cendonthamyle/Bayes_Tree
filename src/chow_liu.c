#include "chow_liu.h"
#include "mutual_info.h"

#include <stdlib.h>

static int compare_candidates(const void *left, const void *right){
    const ChowLiuCandidate *a = left;
    const ChowLiuCandidate *b = right;

    if (a->weight > b->weight) return -1;
    if (a->weight < b->weight) return 1;
    if (a->u < b->u) return -1;
    if (a->u > b->u) return 1;
    if (a->v < b->v) return -1;
    if (a->v > b->v) return 1;
    return 0;
}

size_t chow_liu_candidates(
    const Dictionary *dictionary,
    const unsigned char values[],
    size_t row_count,
    ChowLiuCandidate candidates[]
){
    if (dictionary == NULL || values == NULL || candidates == NULL ||
        row_count == 0 || dictionary->variable_count > DICTIONARY_MAX_VARIABLES){
        return 0;
    }

    size_t count = 0;
    for (size_t u = 0; u < dictionary->variable_count; ++u){
        for (size_t v = u + 1; v < dictionary->variable_count; ++v){
            double weight = mutual_information(dictionary, values, row_count, u, v);
            candidates[count++] = (ChowLiuCandidate){u, v, weight};
        }
    }

    qsort(candidates, count, sizeof candidates[0], compare_candidates);
    return count;
}

static size_t find_root(size_t parent[], size_t node){
    if (parent[node] != node){
        parent[node] = find_root(parent, parent[node]);
    }

    return parent[node];
}

size_t chow_liu_build(
    const Dictionary *dictionary,
    const unsigned char values[],
    size_t row_count,
    ChowLiuEdge edges[]
){
    if (dictionary == NULL || values == NULL || edges == NULL || row_count == 0) {
        return 0;
    }

    size_t n = dictionary->variable_count;
    if (n <= 1 || n > DICTIONARY_MAX_VARIABLES){
        return 0;
    }

    ChowLiuCandidate candidates[CHOW_LIU_MAX_PAIRS];
    size_t candidate_count =
        chow_liu_candidates(dictionary, values, row_count, candidates);

    size_t parent[DICTIONARY_MAX_VARIABLES];
    unsigned char rank[DICTIONARY_MAX_VARIABLES] = {0};

    for (size_t node = 0; node < n; ++node){
        parent[node] = node;
    }

    size_t edge_count = 0;

    for (size_t i = 0; i < candidate_count && edge_count < n - 1; ++i){
        ChowLiuCandidate candidate = candidates[i];
        size_t root_u = find_root(parent, candidate.u);
        size_t root_v = find_root(parent, candidate.v);

        if (root_u == root_v){continue;}

        if (rank[root_u] < rank[root_v]){
            parent[root_u] = root_v;
        } else{
            parent[root_v] = root_u;

            if (rank[root_u] == rank[root_v]){
                ++rank[root_u];
            }
        }

        edges[edge_count++] = (ChowLiuEdge){
            .parent = candidate.u,
            .child = candidate.v,
            .weight = candidate.weight
        };
    }

    return edge_count;
}

void chow_liu_describe_tree(
    const ChowLiuEdge edges[],
    size_t edge_count,
    ChowLiuTreeInfo *info
){
    for (size_t node = 0; node < DICTIONARY_MAX_VARIABLES; ++node){
        info->degree[node] = 0;
    }
    info->total_weight = 0.0;

    for (size_t i = 0; i < edge_count; ++i){
        size_t u = edges[i].parent;
        size_t v = edges[i].child;

        info->neighbors[u][info->degree[u]++] = v;
        info->neighbors[v][info->degree[v]++] = u;
        info->total_weight += edges[i].weight;
    }
}

int chow_liu_orient_tree(
    const ChowLiuEdge edges[],
    size_t edge_count,
    size_t variable_count,
    size_t root,
    ChowLiuDirectedTree *directed
){
    if (variable_count > DICTIONARY_MAX_VARIABLES ||
        root >= variable_count ||
        edge_count != variable_count - 1){
        return 0;
    }

    size_t queue[DICTIONARY_MAX_VARIABLES];
    unsigned char visited[DICTIONARY_MAX_VARIABLES] = {0};
    size_t front = 0;
    size_t back = 0;

    directed->root = root;
    directed->edge_count = 0;
    directed->parent_by_node[root] = CHOW_LIU_NO_PARENT;

    visited[root] = 1;
    queue[back++] = root;

    while (front < back){
        size_t parent = queue[front++];

        for (size_t i = 0; i < edge_count; ++i){
            const ChowLiuEdge *edge = &edges[i];
            size_t child;

            if (edge->parent == parent){
                child = edge->child;
            } else if (edge->child == parent){
                child = edge->parent;
            } else {
                continue;
            }

            if (visited[child]){
                continue;
            }

            visited[child] = 1;
            queue[back++] = child;
            directed->parent_by_node[child] = parent;

            directed->edges[directed->edge_count++] = (ChowLiuEdge){
                .parent = parent,
                .child = child,
                .weight = edge->weight
            };
        }
    }

    return back == variable_count;
}