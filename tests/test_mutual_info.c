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

    const double tolerance = 1e-12;

    double mi_ab = mutual_information(&dict, indep_values, 4, 0, 1);
    assert(approx_equal(mi_ab, 0.0, tolerance));

    double expected_aa = 0.75 * log2(1.5) + 0.25 * log2(0.5);
    double mi_aa = mutual_information(&dict, indep_values, 4, 0, 0);
    assert(approx_equal(mi_aa, expected_aa, tolerance));

    double expected_ac = 0.3 * log2(1.5) + 0.1 * log2(0.5)
                       + 0.2 * log2(2.0 / 3.0) + 0.4 * log2(4.0 / 3.0);
    double mi_ac = mutual_information(&dict, indep_values, 4, 0, 2);
    double mi_ca = mutual_information(&dict, indep_values, 4, 2, 0);
    assert(approx_equal(mi_ac, expected_ac, tolerance));
    assert(approx_equal(mi_ca, mi_ac, tolerance));

    unsigned char missing_state_values[4 * 3] = {
        0, 0, 0,
        0, 1, 0,
        1, 0, 1,
        1, 1, 1
    };

    double expected_missing = 0.6 * log2(1.5) + 0.2 * log2(0.5);
    double mi_missing = mutual_information(&dict, missing_state_values, 4, 0, 2);
    assert(approx_equal(mi_missing, expected_missing, tolerance));

    puts("Mutual information test passed.");
    return EXIT_SUCCESS;
}