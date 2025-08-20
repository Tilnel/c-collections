#include "linear.h"
#include <assert.h>
#include <memory.h>
#include <stdlib.h>

#define LINEAR_INIT_CAP 16

void linear_init(void *vl) {
  linear_t *l = vl;
  l->head = l->tail = l->length = 0;
  l->capacity = LINEAR_INIT_CAP;
  l->obj = malloc(sizeof(void *) * l->capacity);
}

static void linear_recap(void *vl, int cap_new) {
  linear_t *l = vl;
  assert(l->length <= cap_new);
  void **obj_new = malloc(sizeof(void *) * cap_new);
  for (int i = 0; i < l->length; i++) {
    obj_new[i] = l->obj[(l->head + i) % l->length];
  }
  free(l->obj);
  l->obj = obj_new;
  l->head = 0;
  l->tail = l->length;
  l->capacity = cap_new;
}

int linear_size(void *vl) { return ((linear_t *)vl)->length; }

bool linear_empty(void *vl) { return ((linear_t *)vl)->length == 0; }

void linear_push_back(void *vl, void *obj) {
  linear_t *l = vl;
  if (l->length * 4 > l->capacity * 3)
    linear_recap(l, l->capacity * 2);
  l->obj[l->tail] = obj;
  l->tail = (l->tail + 1) % l->capacity;
  l->length++;
}

void linear_push_front(void *vl, void *obj) {
  linear_t *l = vl;
  if (l->length * 4 > l->capacity * 3)
    linear_recap(l, l->capacity * 2);
  l->head--;
  if (l->head < 0)
    l->head = l->capacity - 1;
  l->obj[l->head] = obj;
  l->length++;
}

bool linear_pop_back(void *vl) {
  linear_t *l = vl;
  if (l->length == 0)
    return false;
  if (l->capacity >= 2 * LINEAR_INIT_CAP && l->length * 4 <= l->capacity)
    linear_recap(l, l->capacity / 2);
  l->tail--;
  if (l->tail < 0)
    l->tail = l->capacity - 1;
  l->obj[l->tail] = NULL;
  l->length--;
  return true;
}

bool linear_pop_front(void *vl) {
  linear_t *l = vl;
  if (l->length == 0)
    return false;
  if (l->capacity >= 2 * LINEAR_INIT_CAP && l->length * 4 <= l->capacity)
    linear_recap(l, l->capacity / 2);
  l->obj[l->head] = NULL;
  l->head = (l->head + 1) % l->capacity;
  l->length--;
  return true;
}

void *linear_front(void *vl) {
  linear_t *l = vl;
  if (l->length == 0)
    return NULL;
  return l->obj[l->head];
}

void *linear_back(void *vl) {
  linear_t *l = vl;
  if (l->length == 0)
    return NULL;
  int index = l->tail - 1;
  if (index < 0)
    index = l->capacity - 1;
  return l->obj[index];
}

void *linear_at(void *vl, int index) {
  linear_t *l = vl;
  assert(l->length != l->capacity);
  if (l->head <= index && index < l->tail)
    return l->obj[index];

  if (l->tail < l->head && ((0 <= index && index < l->tail) ||
                            (l->head <= index && index < l->capacity)))
    return l->obj[index];
  return NULL;
}

void linear_clear(void *vl) {
  linear_t *l = vl;
  for (int i = 0; i < l->length; i++) {
    int index = (l->head + i) % l->length;
    l->obj_destroy(l->obj[index]);
    l->obj[index] = NULL;
  }
  free(l->obj);
  l->obj = NULL;
  l->head = l->tail = l->length = 0;
  l->capacity = LINEAR_INIT_CAP;
  l->obj = malloc(sizeof(void *) * LINEAR_INIT_CAP);
}

void linear_destroy(void *vl) {
  linear_t *l = vl;
  for (int i = 0; i < l->length; i++) {
    int index = (l->head + i) % l->length;
    l->obj_destroy(l->obj[index]);
    l->obj[index] = NULL;
  }
  free(l->obj);
  l->obj = NULL;
  free(l);
}
