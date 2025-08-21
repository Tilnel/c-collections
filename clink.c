#include <clink.h>

node_l* new_node_l() {
	node_l* n = malloc(sizeof(node_l));
	n->next = n;
	n->pre = n;
	return n;
}

link* create_link() {
	link* l = malloc(sizeof(link));
	l->head.pre = l->tail.next = NULL;
	l->head.next = &(l->tail);
	l->tail.pre = &(l->head);
	return l;
}

bool link_empty(link* l) {
	if (l->head.next == &(l->tail)) return true;
	return false;
}

node_l* link_end(link* l) {
	return &(l->tail);
}

node_l* link_begin(link* l) {
	return l->head.next;
}

int link_front(link* l) {
	return link_begin(l)->val;
}

int link_back(link* l) {
	return link_end(l)->pre->val;
}

bool link_push_back(link* l, int val) {
	node_l* n = new_node_l();
	n->val = val;
	n->next = &(l->tail);
	n->pre = l->tail.pre;
	l->tail.pre->next = n;
	l->tail.pre = n;
	return true;
}

bool link_pop_back(link* l) {
	if (link_empty(l)) return false;
	node_l* end = link_end(l);
	node_l* n = end->pre;
	node_l* new_back = n->pre;
	free(n);
	new_back->next = end;
	end->pre = new_back;
	return true;
}

bool link_push_front(link* l, int val) {
	node_l* n = new_node_l();
	n->val = val;
	n->next = link_begin(l);
	link_begin(l)->pre = n;
	n->pre = &(l->head);
	l->head.next = n;
	return true;
}

bool link_pop_front(link* l) {
	if (link_empty(l)) return false;
	node_l* head = &(l->head);
	node_l* n = head->next;
	node_l* new_begin= n->next;
	free(n);
	head->next = new_begin;
	new_begin->pre = head;
	return true;
}

node_l* link_find(link* l, int val) {
	if (link_empty(l)) return NULL;
	node_l* n = l->head.next;
	while (n != &(l->tail)) {
		if (n->val == val) return n;
		n = n->next;
	}
	return NULL;
}

bool link_exist(link* l, node_l* n) {
	if (link_empty(l)) return false;
	node_l* it = l->head.next;
	while (it != &(l->tail)) {
		if (it == n) return true;
		it = it->next;
	}
	return false;
}

bool link_erase(link* l, node_l* n) {
	if (link_empty(l)) return false;
	if (!link_exist(l, n)) return false;
	n->pre->next = n->next;
	n->next->pre = n->pre;
	return true;
}

void link_traverse(link* l) {
	if (link_empty(l)) return;
	node_l* it = l->head.next;
	while (it != &l->tail) {
		printf("%d ", it->val);
		it = it->next;
	}
	printf("\n");
	return;
}

void link_clear(link* l) {
	while (!(link_empty(l))) {
		link_pop_back(l);
	}
}

void destory_link(link *l) {
	link_clear(l);
	free(l);
}

link_iterator link_next	(link *l, link_iterator it) {
	TODO();
}
