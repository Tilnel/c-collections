#include <set.h>

set create_set() {
    set s = create_rbtree();
    return s;
}

void set_clear(set s) {
    rbtree_clear(s);
}

bool set_empty(set s) {
    return rbtree_empty(s);
}

int set_size(set s) {
    return s->size;
}

bool set_insert(set s, int val) {
    return rbtree_insert_unique(s, val);
}

bool set_delete(set s, int val) {
    return rbtree_delete(s, val);
}

bool set_erase(set s, setitem it) {
    return rbtree_erase(s, it);
}

bool set_exist(set s, int val) {
    return rbtree_exist(s, val);
}

setitem set_find(set s, int val) {
    return rbtree_find(s, val);
}

set_iterator set_begin(set s) {
    return rbtree_begin(s);
}

set_iterator set_next(set s, set_iterator it) {
    return rbtree_next(s, it);
}