#include "linear.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>

vector_t *matrix_mul(vector_t *a, vector_t *b)
{
  if (a->empty(a) || b->empty(b))
    return NULL;
  int rowa = a->size(a);
  vector_t *a0 = a->at(a, 0);
  int cola = a0->size(a0);

  int rowb = b->size(b);
  vector_t *b0 = b->at(b, 0);
  int colb = b0->size(b0);

  if (cola != rowb)
    return NULL;

  vector_t *r = vector_create(linear_destroy);
  for (int i = 0; i < rowa; i++) {
    vector_t *v = vector_create(free);
    for (int j = 0; j < colb; j++) {
      int *result = malloc(sizeof(int));
      *result = 0;
      for (int k = 0; k < cola; k++) {
        vector_t *ai = a->at(a, i);
        int *aik = ai->at(ai, k);
        vector_t *bk = b->at(b, k);
        int *bkj = bk->at(bk, j);
        *result += *aik * *bkj;
      }
      v->push_back(v, result);
    }
    r->push_back(r, v);
  }
  return r;
}

void matrix_print(vector_t *m) {
  int x = m->size(m);
  vector_t *m0 = m->at(m, 0);
  int y = m0->size(m0);

  for (int i = 0; i < x; i++)
  {
    vector_t *mi = m->at(m, i);
    for (int j = 0; j < y; j++)
    {
      int *mij = mi->at(mi, j);
      printf("%d ", *mij);
    }
    printf("\n");
  }
}

int main() {
  int m, n;
  scanf("%d%d", &m, &n);
  vector_t *a = vector_create(linear_destroy);
  for (int i = 0; i < m; i++) {
    vector_t *v = vector_create(free);
    for (int j = 0; j < n; j++) {
      int *x = malloc(sizeof(int));
      scanf("%d", x);
      v->push_back(v, x);
    }
    a->push_back(a, v);
  }

  scanf("%d%d", &m, &n);
  vector_t *b = vector_create(linear_destroy);
  for (int i = 0; i < m; i++) {
    vector_t *v = vector_create(free);
    for (int j = 0; j < n; j++) {
      int *x = malloc(sizeof(int));
      scanf("%d", x);
      v->push_back(v, x);
    }
    b->push_back(b, v);
  }

  auto t = matrix_mul(a, b);
  if (t == NULL)
  {
    printf("Can't calc\n");
    goto freeab;
  }
  matrix_print(t);
  t->destroy(t);
freeab:
  a->destroy(a);
  b->destroy(b);
}

