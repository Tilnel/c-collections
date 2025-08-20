#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

typedef void (*destroy_func_t)(void *);
typedef bool (*less_func_t)(void *, void *);

typedef struct heap {
  void **obj;
  int length;
  int capacity;

  destroy_func_t obj_destroy;
  less_func_t obj_less;
} heap_t;

#define HEAP_INIT_CAP 16
void heap_init(void *vh) {
  heap_t *h = vh;
  h->capacity = HEAP_INIT_CAP;
  h->length = 0;
  h->obj = malloc(sizeof(void *) * h->capacity);
}

void heap_recap(heap_t *h, int cap_new) {
  assert(h->length <= cap_new);
  h->obj = realloc(h->obj, sizeof(void *) * cap_new);
  h->capacity = cap_new;
}

void min_heapify(heap_t *h, int i) {
  int smallest = i;
  int left = 2 * i + 1;
  int right = 2 * i + 2;

  if (left < h->length && h->obj_less(h->obj[left], h->obj[smallest])) {
    smallest = left;
  }

  if (right < h->length && h->obj_less(h->obj[right], h->obj[smallest])) {
    smallest = right;
  }

  if (smallest != i)
  {
    void *tmp = h->obj[i];
    h->obj[i] = h->obj[smallest];
    h->obj[smallest] = tmp;
    min_heapify(h, smallest);
  }
}

int heap_size(void *vh) { return ((heap_t *)vh)->length; }

bool heap_empty(void *vh) { return ((heap_t *)vh)->length == 0; }

void heap_push(void *vh, void *obj) {
  heap_t *h = vh;
  if (h->length * 4 > h->capacity * 3)
    heap_recap(h, h->capacity * 2);

  int i = h->length;
  h->obj[i] = obj;
  h->length++;

  while (i > 0 && h->obj_less(h->obj[i], h->obj[(i - 1) / 2])) {
    void *tmp = h->obj[i];
    h->obj[i] = h->obj[(i - 1) / 2];
    h->obj[(i - 1) / 2] = tmp;
    i = (i - 1) / 2;
  }

}

void *heap_front(void *vh) {
  heap_t *h = vh;
  if (h->length == 0)
    return NULL;
  return h->obj[0];
}

bool heap_pop(void *vh) {
  heap_t *h = vh;
  if (h->length == 0)
    return false;
  if (h->capacity >= 2 * HEAP_INIT_CAP && h->length * 4 <= h->capacity)
    heap_recap(h, h->capacity / 2);
  h->obj[0] = h->obj[h->length - 1];
  h->obj[h->length - 1] = NULL;
  h->length--;
  min_heapify(h, 0);
  return true;
}

void heap_destroy(void *vh) {
  heap_t *h = vh;
  for (int i = 0; i < h->length; i++) 
  {
    h->obj_destroy(h->obj[i]);
    h->obj[i] = NULL;
  }
  free(h->obj);
  h->obj = NULL;
  free(h);
}

typedef struct priority_queue {
  void **obj;
  int length;
  int capacity;

  destroy_func_t obj_destroy;
  less_func_t obj_less;
  bool (*empty)(void *);
  int (*size)(void *);
  void *(*front)(void *);
  void (*push)(void *, void *);
  bool (*pop)(void *);
  void (*destroy)(void *);
} priority_queue_t;

priority_queue_t *create_priority_queue(destroy_func_t obj_destroy,
                                        less_func_t obj_less) {
  priority_queue_t *q = malloc(sizeof(priority_queue_t));
  heap_init(q);
  q->obj_destroy = obj_destroy;
  q->obj_less = obj_less;
  q->size = heap_size;
  q->empty = heap_empty;
  q->front = heap_front;
  q->push = heap_push;
  q->pop = heap_pop;
  q->destroy = heap_destroy;
  return q;
}

bool int_less(void *va, void *vb) {
  return *((int *)va) < *((int *)vb);
}

int main() {
  auto pq = create_priority_queue(free, int_less); 
  for (int i = 0; i < 100; i++) {
    int *x = malloc(sizeof(int));
    *x = rand() % 10000;
    pq->push(pq, x);
  }

  for (int i = 0; i < 50; i++) {
    int *x = pq->front(pq);
    printf("%d ", *x);
    pq->pop(pq);
    free(x);
  }
  printf("\n");
  pq->destroy(pq);
}
