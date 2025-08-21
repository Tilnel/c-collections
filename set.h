#ifndef SET_H
#define SET_H
#include <rbtree.h>

typedef rbtree* set;
typedef node_rb* setitem;
typedef rbtree_iterator set_iterator;
#define set_traverse(s, it) set_iterator it; for (it = set_begin(s); it != NULL; it = set_next(s, it))

set create_set();
void set_clear(set s);
bool set_empty(set s);
int set_size(set s);
bool set_insert(set s, int val);
bool set_delete(set s, int val);
bool set_erase(set s, setitem it);
bool set_exist(set s, int val);
setitem set_find(set s, int val);
set_iterator set_begin(set s);
set_iterator set_next(set s, set_iterator it);

#endif