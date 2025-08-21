/*
#include <unordered_set.h>
#include <string.h>
#include <hash.h>

// static

static inline double load(unordered_set *s) {
	return 1.0 * s->size / s->listsize;
}

static void uprehash(unordered_set *s) {
	newlistsize = s->listsize * 2;
	newentry = malloc(newlistsize * sizeof(link*));
	for (int i = 0; i < newlistsize; i++) {
		newentry[i] = create_link();
	}
	for (int i = 0; i < s->listsize; i++) {
		for (link_iterator it = link_begin(s->entry[i]); it = link_next(s->entry[i], it); it != link_end(s->entry[i])) {
			int index = hash(newlistsize, it->val);
			link_push_back(newentry[index], it->val);
		}
		link_clear(s->entry[i]);
	}
	free(s->entry);
	s->entry = newentry;
}

static void downrehash(unordered_set *s) {
	newlistsize = s->listsize / 2;
	newentry = malloc(newlistsize * sizeof(link*));
	for (int i = 0; i < newlistsize; i++) {
		newentry[i] = create_link();
	}
	for (int i = 0; i < s->listsize; i++) {
		for (link_iterator it = link_begin(s->entry[i]); it = link_next(s->entry[i], it); it != link_end(s->entry[i])) {
			int index = hash(newlistsize, it->val);
			link_push_back(newentry[index], it->val);
		}
		link_clear(s->entry[i]);
	}
	free(s->entry);
	s->entry = newentry;
}
			
static inline void unordered_set_init_link(unordered_set *s) {
    for (int i = 0; i < s->listsize; i++) {
        s->entry[i] = create_link();
    }
}

unordered_set* create_unordered_set() {
    unordered_set *s = malloc(sizeof(unordered_set)); 
	s.entry = malloc(16 * sizeof(link*)); 
	s.listsize = 16;
    s.size = 0;
    unordered_set_init_link(s);
    return s;
}

bool unordered_set_insert(unordered_set *s, int key) {
	int index = hash(s->listsize, key);
	if (link_exists(s->entry[index], key)) return false;
	link_push_back(s->entry[index], key);
	s->size++;
	if (load > 0.5) uprehash(s);
	return true;
}

bool unordered_set_erase(unordered_set *s, int key) {
	int index = hash(s->listsize, key);
	node_l *n;
	if (n = link_find(s->entry[index], key)) {
		link_erase(s->entry[index], n);
	} else return false;
		
	s->size--;
	if (load < 0.25 && s->listsize > 16) downrehash(s);
	return true;
}
	



*/
