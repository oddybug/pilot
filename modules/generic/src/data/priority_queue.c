#include "data/priority_queue.h"

#include <assert.h>
#include <errno.h>
#include <malloc.h>

#include "generic.h"
#include "log.h"

struct priority_q {
  /**
   * @brief Array holding the three
   */
  void **data;

  u32 max_size;
  u32 size;

  gen_cmp_T cmp;
};

s32 gen_priority_q_new(priority_q_T *q, u32 max_elements, gen_cmp_T cmp) {

  if (!q) {
    ERROR("Priority queue output pointer cannot be NULL\n");
    return -1;
  }

  if (max_elements == 0) {
    ERROR("`max_elements` cannot be zero\n");
    goto err;
  }

  if (cmp == NULL) {
    ERROR("`cmp` cannot be zero\n");
    goto err;
  }

  priority_q_T tmp = gen_malloc(sizeof(struct priority_q));
  if (!tmp)
    goto err;

  tmp->data = gen_malloc(sizeof(void *) * max_elements);
  if (!tmp->data)
    goto err_array;

  tmp->cmp = cmp;
  tmp->max_size = max_elements;
  tmp->size = 0;

  *q = tmp;

  return 0;
err_array:
  free(tmp);
err:
  return -1;
};

/**
 * @brief Sift up the priority queue
 *
 * @param q The queue that will be sorted
 * @param n Inital node to be evaluated
 * @return
 */
static s32 gen_priority_sift_up_(priority_q_T q, u32 n) {
  while (n > 0) {
    u32 parent = (n - 1) / 2;
    void *priority = q->cmp(q->data[n], q->data[parent]);

    if (!priority) {
      ERROR("Priority comparator returned NULL\n");
      return -1;
    }

    if (priority != q->data[n]) {
      break;
    }

    void *tmp = q->data[n];
    q->data[n] = q->data[parent];
    q->data[parent] = tmp;
    n = parent;
  }

  return 0;
}

/**
 * @brief Sift down the priority queue
 *
 * @param q The queue to sift down
 * @param idx the node to sift
 * @return 0 on succes otherwise -1
 */
static s32 gen_priority_sift_down_(priority_q_T q, u32 idx) {

  while (true) {
    u32 left = 2u * idx + 1u;
    u32 right = left + 1u;
    u32 best = idx;

    if (left < q->size) {
      void *win = q->cmp(q->data[left], q->data[best]);
      if (!win)
        goto err_cmp_null;

      if (win == q->data[left])
        best = left;
    }

    if (right < q->size) {
      void *win = q->cmp(q->data[right], q->data[best]);
      if (!win)
        goto err_cmp_null;

      if (win == q->data[right])
        best = right;
    }

    if (best == idx)
      break;

    void *tmp = q->data[idx];
    q->data[idx] = q->data[best];
    q->data[best] = tmp;
    idx = best;
  }

  return 0;
err_cmp_null:
  ERROR("Priority comparator returned NULL\n");
  return -1;
}

s32 gen_priority_q_pop(priority_q_T q, void **value) {

  if (!value) {
    ERROR("value output pointer cannot be NULL\n");
    return -1;
  }

  if (!q) {
    ERROR("Priority queue pointer is NULL\n");
    return -1;
  }

  if (q->size == 0) {
    ERROR("Cannot pop from empty priority queue\n");
    return -1;
  }

  void *top = q->data[0];
  q->size--;

  if (q->size > 0) {
    q->data[0] = q->data[q->size];
    q->data[q->size] = NULL;
    if (gen_priority_sift_down_(q, 0) != 0) {
      return -1;
    }
  } else {
    q->data[0] = NULL;
  }

  if (value) {
    *value = top;
  }

  return 0;
}

s32 gen_priority_q_push(priority_q_T q, void *value) {

  if (!q) {
    ERROR("Priority queue pointer is NULL\n");
    goto err;
  }

  if (!value) {
    ERROR("value is NULL\n");
    goto err;
  }

  if (q->size >= q->max_size) {
    ERROR("Priority queue is full (size: %u, max_size: %u)\n", q->size,
          q->max_size);
    goto err;
  }

  u32 idx = q->size;
  q->data[idx] = value;
  q->size++;

  if (gen_priority_sift_up_(q, idx) != 0) {
    q->size--;
    q->data[q->size] = NULL;
    goto err;
  }

  return 0;
err:
  return -1;
};

s32 gen_priority_q_peek(priority_q_T q, void **value) {

  if (!value) {
    ERROR("output value pointer cannot be NULL\n");
    return -1;
  }

  if (!q) {
    ERROR("Priority queue pointer is NULL\n");
    return -1;
  }

  if (q->size == 0) {
    ERROR("Cannot peek empty priority queue\n");
    return -1;
  }

  *value = q->data[0];
  return 0;
}

s32 gen_priority_q_size(priority_q_T q, u32 *size) {
  if (!q) {
    ERROR("Priority queue pointer is NULL\n");
    return -1;
  }

  if (!size) {
    ERROR("Output size pointer is NULL\n");
    return -1;
  }

  *size = q->size;
  return 0;
}

s32 gen_priority_q_free(priority_q_T q) {
  if (!q) {
    ERROR("Priority queue pointer is NULL\n");
    return -1;
  }
  if (!q->data) {
    ERROR("Priority queue data is NULL\n");
    return -1;
  }

  free(q->data);
  q->data = NULL;
  free(q);

  return 0;
}
