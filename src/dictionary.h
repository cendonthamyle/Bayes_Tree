#ifndef BAYES_TREE_DICTIONARY_H
#define BAYES_TREE_DICTIONARY_H

#include <stddef.h> 
#include <stdio.h> 

#define DICTIONARY_MAX_VARIABLES 64
#define DICTIONARY_MAX_STATES 4
#define DICTIONARY_TEXT_SIZE 64

typedef struct{
    char name[DICTIONARY_TEXT_SIZE];
    char states[DICTIONARY_MAX_STATES][DICTIONARY_TEXT_SIZE];
    size_t state_count; 
} Variable;

typedef struct{
    Variable variables[DICTIONARY_MAX_VARIABLES]; 
    size_t variable_count;              
} Dictionary;

int dictionary_load(FILE *input, Dictionary *dictionary);

#endif