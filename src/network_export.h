#ifndef BAYES_TREE_NETWORK_EXPORT_H
#define BAYES_TREE_NETWORK_EXPORT_H

#include "chow_liu.h"

int export_network_js(
    const Dictionary *dictionary,
    const ChowLiuDirectedTree *directed
);

#endif