#ifndef RBTREE_H
#define RBTREE_H
#include <common.h>
#define rbtree_traverse(t, it) for (rbtree_iterator it = rbtree_begin(t); it != NULL; it = rbtree_next(t, it))

#define BLACK 0
#define RED 1
typedef struct node_rb {
    int key;
    bool color;         // 0 for black and 1 for red
    struct node_rb *left, *right;
    struct node_rb *parent;
} node_rb;

typedef struct rbtree {
    node_rb *root;
    int size;
} rbtree;

typedef node_rb* rbtree_iterator;

// extern
node_rb*    new_node_rb     ();
node_rb*    make_node_rb    (int val, bool color);
rbtree*     create_rbtree   ();
void        rbtree_clear    (rbtree* t);
bool        rbtree_empty    (rbtree* t);
int         rbtree_size     (rbtree* t);
bool        rbtree_insert_unique   (rbtree* t, int val);
bool        rbtree_insert   (rbtree* t, int val);
node_rb*    rbtree_find     (rbtree* t, int val);
node_rb*    rbtree_begin    (rbtree* t);
bool        rbtree_exist    (rbtree* t, int val);
bool        rbtree_delete   (rbtree* t, int val);
bool        rbtree_erase    (rbtree* t, node_rb* node);
rbtree_iterator rbtree_next (rbtree* t, rbtree_iterator it);

#endif