#include <stdlib.h>

typedef struct linear {
  void **obj;
  int head, tail;
  int capacity;
  int length;

  void (*obj_destroy)(void *);
} linear_t;

typedef void (*destroy_func_t)(void *);

void linear_init(void *l);
int linear_size(void *l);
bool linear_empty(void *l);
void linear_push_back(void *l, void *obj);
void linear_push_front(void *l, void *obj);
bool linear_pop_back(void *l);
bool linear_pop_front(void *l);
void *linear_back(void *l);
void *linear_front(void *l);
void *linear_at(void *l, int index);
void linear_clear(void *l);
void linear_destroy(void *l);

typedef struct queue {
  void **obj;
  int head, tail;
  int capacity;
  int length;

  destroy_func_t obj_destroy;
  int (*size)(void *);
  bool (*empty)(void *);
  void (*push)(void *, void *);
  bool (*pop)(void *);
  void *(*front)(void *);
  void (*clear)(void *);
  void (*destroy)(void *);
} queue_t;

static inline queue_t *queue_create(destroy_func_t obj_destroy) {
  queue_t *q = malloc(sizeof(queue_t));
  linear_init((linear_t *)q);
  q->obj_destroy = obj_destroy;
  q->size = linear_size;
  q->empty = linear_empty;
  q->push = linear_push_back;
  q->pop = linear_pop_front;
  q->front = linear_front;
  q->clear = linear_clear;
  q->destroy = linear_destroy;
  return q;
}

typedef struct vector {
  void **obj;
  int head, tail;
  int capacity;
  int length;

  destroy_func_t obj_destroy;
  int (*size)(void *);
  bool (*empty)(void *);
  void (*push_back)(void *, void *);
  void *(*at)(void *, int index);
  void (*clear)(void *);
  void (*destroy)(void *);
} vector_t;

static inline vector_t *vector_create(destroy_func_t obj_destroy) {
  vector_t *v = malloc(sizeof(queue_t));
  linear_init((linear_t *)v);
  v->obj_destroy = obj_destroy;
  v->size = linear_size;
  v->empty = linear_empty;
  v->push_back = linear_push_back;
  v->at = linear_at;
  v->clear = linear_clear;
  v->destroy = linear_destroy;
  return v;
}
