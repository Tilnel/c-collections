#ifndef LINK_H
#define LINK_H 
#include <common.h>

typedef struct node_l {
	int val;
	struct node_l* next;
	struct node_l* pre;
} node_l;

typedef struct link {
	node_l head, tail;
} link;

typedef node_l* link_iterator;

node_l* 	new_node_l		();
link* 	create_link		();
void	destory_link	(link *l);
bool 	link_empty		(link* l);
node_l* 	link_end		(link* l);
node_l* 	link_begin		(link* l);
int		link_front 		(link* l);
int		link_back 		(link* l);
bool 	link_push_back	(link* l, int val);
bool 	link_pop_back	(link* l);
bool 	link_push_front	(link* l, int val);
bool 	link_pop_front	(link* l);

/*  search value in link. If not exist, or l is NULL, function will return NULL
    else will return the pointer  */
node_l* 	link_find		(link* l, int val);
bool 	link_exist		(link* l, node_l* n);
bool 	link_erase		(link* l, node_l* n);
void 	link_traverse	(link* l);
void	link_clear		(link *l);
link_iterator link_next	(link *l, link_iterator it);

#endif
