#include <rbtree.h>

// internal api

static inline void rbtree_left_rotate(rbtree* t, node_rb* x) {
    node_rb* y = x->right;

    x->right = y->left;
    if (y->left != NULL)
        y->left->parent = x;

    y->parent = x->parent;

    if (x->parent == NULL) {
        t->root = y;
    }
    else {
        if (x->parent->left == x)
            x->parent->left = y;
        else
            x->parent->right = y;
    }
    y->left = x;
    x->parent = y;
}

static inline void rbtree_right_rotate(rbtree* t, node_rb* y) {
    node_rb* x = y->left;

    y->left = x->right;
    if (x->right != NULL)
        x->right->parent = y;

    x->parent = y->parent;

    if (y->parent == NULL) {
        t->root = x;
    }
    else {
        if (y->parent->right == y)
            y->parent->right = x;
        else
            y->parent->left = x;
    }
    x->right = y;
    y->parent = x;
}

static inline void rbtree_insert_fixup(rbtree* t, node_rb* node) {
    node_rb* parent, * gparent;

    while ((parent = node->parent) && parent->color == RED) {
        gparent = parent->parent;
        if (parent == gparent->left) {
            node_rb* uncle = gparent->right;
            if (uncle && uncle->color == RED) {
                uncle->color = BLACK;
                parent->color = BLACK;
                gparent->color = RED;
                node = gparent;
                continue;
            }
            if (parent->right == node) {
                node_rb* tmp;
                rbtree_left_rotate(t, parent);
                tmp = parent;
                parent = node;
                node = tmp;
            }
            // uncle.color == BLACK
            parent->color = BLACK;
            gparent->color = RED;
            rbtree_right_rotate(t, gparent);
        }
        else {
            node_rb* uncle = gparent->left;
            if (uncle && uncle->color == RED) {
                uncle->color = BLACK;
                parent->color = BLACK;
                gparent->color = RED;
                node = gparent;
                continue;
            }
            if (parent->left == node) {
                node_rb* tmp;
                rbtree_right_rotate(t, parent);
                tmp = parent;
                parent = node;
                node = tmp;
            }
            // uncle.color == BLACK
            parent->color = BLACK;
            gparent->color = RED;
            rbtree_left_rotate(t, gparent);
        }
    }
    t->root->color = BLACK;
}

static inline void rbtree_delete_fixup(rbtree* t, node_rb* node, node_rb* parent) {
    node_rb* other;
    node_rb* root = t->root;
    while ((!node || node->color == BLACK) && node != root) {
        if (parent->left == node) {
            other = parent->right;
            if (other->color == RED) {
                other->color = BLACK;
                parent->color = RED;
                rbtree_left_rotate(t, parent);
                other = parent->right;
            }
            if ((!other->left || other->left->color == BLACK) &&
                (!other->right || other->right->color == BLACK)) {
                other->color = RED;
                node = parent;
                parent = node->parent;
            }
            else {
                if (!other->right || other->right->color == BLACK) {
                    other->left->color = BLACK;
                    other->color = RED;
                    rbtree_right_rotate(t, other);
                    other = parent->right;
                }
                other->color = parent->color;
                parent->color = BLACK;
                other->right->color = BLACK;
                rbtree_left_rotate(t, parent);
                node = root;
                break;
            }
        }
        else {
            other = parent->left;
            if (other->color == RED) {
                other->color = BLACK;
                parent->color = RED;
                rbtree_right_rotate(t, parent);
                other = parent->left;
            }
            if ((!other->left || other->left->color == BLACK) &&
                (!other->right || other->right->color == BLACK)) {
                other->color = RED;
                node = parent;
                parent = node->parent;
            }
            else {
                if (!other->left || other->left->color == BLACK) {
                    other->right->color = BLACK;
                    other->color = RED;
                    rbtree_left_rotate(t, other);
                    other = parent->left;
                }
                other->color = parent->color;
                parent->color = BLACK;
                other->left->color = BLACK;
                rbtree_right_rotate(t, parent);
                node = root;
                break;
            }
        }
    }
    if (node) node->color = BLACK;
}

// extern

node_rb* new_node_rb() {
    node_rb* n = (node_rb*)malloc(sizeof(node_rb));
    return n;
}

node_rb* make_node_rb(int val, bool color) {
    node_rb* n = new_node_rb();
    n->key = val;
    n->color = color;
    n->left = n->right = NULL;
    n->parent = NULL;
    return n;
}

rbtree* create_rbtree() {
    rbtree* t = (rbtree*)malloc(sizeof(rbtree));
    t->size = 0;
    t->root = NULL;
    return t;
}

void rbtree_clear_from_root(node_rb* root) {
    if (root == NULL) return;
    rbtree_clear_from_root(root->left);
    rbtree_clear_from_root(root->right);
    free(root);
}

void rbtree_clear(rbtree* t) {
    rbtree_clear_from_root(t->root);
    t->size = 0;
}

bool rbtree_empty(rbtree* t) {
    if (t->size == 0) return true;
    return false;
}

int rbtree_size(rbtree* t) {
    return t->size;
}

node_rb* rbtree_find_from_root(node_rb* root, int val) {
    if (root == NULL) return NULL;
    if (val == root->key) return root;
    if (val < root->key) return rbtree_find_from_root(root->left, val);
    return rbtree_find_from_root(root->right, val);
}

node_rb* rbtree_find(rbtree* t, int val) {
    return rbtree_find_from_root(t->root, val);
}

node_rb* rbtree_begin(rbtree* t) {
    node_rb* r = t->root;
    if (r == NULL) return NULL;
    while (r->left != NULL) {
        r = r->left;
    }
    return r;
}

bool rbtree_exist(rbtree* t, int val) {
    return NULL != rbtree_find_from_root(t->root, val);
}

bool rbtree_insert_unique(rbtree* t, int val) {
    node_rb* node = make_node_rb(val, RED);
    node_rb* y = NULL;
    node_rb* x = t->root;

    while (x != NULL) {
        y = x;
        if (node->key == x->key) return false;
        if (node->key < x->key) x = x->left;
        else x = x->right;
    }
    node->parent = y;

    if (y != NULL) {
        if (node->key < y->key) y->left = node;
        else y->right = node;
    }
    else t->root = node;

    rbtree_insert_fixup(t, node);
    t->size++;
    return true;
}

bool rbtree_insert(rbtree* t, int val) {
    node_rb* node = make_node_rb(val, RED);
    node_rb* y = NULL;
    node_rb* x = t->root;

    while (x != NULL) {
        y = x;
        if (node->key < x->key) x = x->left;
        else x = x->right;
    }
    node->parent = y;

    if (y != NULL) {
        if (node->key < y->key) y->left = node;
        else y->right = node;
    }
    else t->root = node;

    rbtree_insert_fixup(t, node);
    t->size++;
    return true;
}

bool rbtree_erase(rbtree* t, node_rb* node) {
    node_rb* child, * parent;
    bool color;

    if ((node->left != NULL) && (node->right != NULL)) {
        node_rb* replace = node;
        replace = replace->right;
        while (replace->left != NULL)
            replace = replace->left;
        if (node->parent) {
            if (node->parent->left == node)
                node->parent->left = replace;
            else node->parent->right = replace;
        }
        else t->root = replace;
        child = replace->right;
        parent = replace->parent;
        color = replace->color;

        if (parent == node) parent = replace;
        else {
            if (child) child->parent = parent;
            parent->left = child;
            replace->right = node->right;
            node->right->parent = replace;
        }
        replace->parent = node->parent;
        replace->color = node->color;
        replace->left = node->left;
        node->left->parent = replace;

        if (color == BLACK)
            rbtree_delete_fixup(t, child, parent);
        free(node);

        t->size--;
        return true;
    }

    if (node->left != NULL) child = node->left;
    else child = node->right;
    parent = node->parent;
    color = node->color;
    if (child) child->parent = parent;

    if (parent) {
        if (parent->left == node)
            parent->left = child;
        else parent->right = child;
    }
    else t->root = child;

    if (color == BLACK)
        rbtree_delete_fixup(t, child, parent);
    free(node);
    
    t->size--;
    return true;
}

bool rbtree_delete(rbtree* t, int val) {
    node_rb* node = rbtree_find(t, val);
    if (node == NULL) return false;
    return rbtree_erase(t, node);
}

rbtree_iterator rbtree_next(rbtree* t, rbtree_iterator it) {
    if (it->right != NULL) {
        node_rb* r = it->right;
        while (r->left != NULL) {
            r = r->left;
        }
        return r;
    }
    if (it == t->root) return NULL;
    
    node_rb* p = it->parent;
    while (p->right == it) {
        it = p;
        if (it == t->root) return NULL;
        p = p->parent;
    }
    return p;
}