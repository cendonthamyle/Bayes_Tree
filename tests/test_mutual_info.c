#include "../src/mutual_info.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static int approx_equal(double a, double b, double eps){
    return fabs(a - b) <= eps;
}

int main(void) {
    Dictionary dict = {0};
    dict.variable_count = 3;
    dict.variables[0].state_count = 2; 
    dict.variables[1].state_count = 2; 
    dict.variables[2].state_count = 3; 

    unsigned char indep_values[4 * 3] = {
        0, 0, 0,
        0, 1, 0,
        1, 0, 1,
        1, 1, 2
    };

    double mi_ab = mutual_information(&dict, indep_values, 4, 0, 1);
    assert(approx_equal(mi_ab, 0.0, 1e-12));

    double mi_aa = mutual_information(&dict, indep_values, 4, 0, 0);
    assert(approx_equal(mi_aa, log(2.0), 1e-12));

    double mi_ac = mutual_information(&dict, indep_values, 4, 0, 2);
    assert(approx_equal(mi_ac, log(2.0), 1e-12));

    puts("Mutual information test passed.");
    return EXIT_SUCCESS;
}