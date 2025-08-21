#ifndef UNORDERED_SET_H
#define UNORDERED_SET_H
#include <common.h>
#include <clink.h>
int r[64];
typedef struct unordered_set {
    link** entry;
    int size, listsize;
} unordered_set;

unordered_set create_unordered_set();

#endif