#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "data/priority_queue.h"
#include "unity.h"

typedef struct task {
  const char *name;
  int priority;
} task_t;

static task_t t_low = {"low", 1};
static task_t t_mid = {"mid", 5};
static task_t t_high = {"high", 10};
static task_t t_top = {"top", 20};

static void *cmp_task_higher_prio(void *a, void *b) {
  task_t *ta = (task_t *)a;
  task_t *tb = (task_t *)b;
  if (!ta) {
    return b;
  }
  if (!tb) {
    return a;
  }
  return (ta->priority >= tb->priority) ? a : b;
}

/* Simulates a comparator error by returning NULL. */
static void *cmp_return_null(void *a, void *b) {
  (void)a;
  (void)b;
  return NULL;
}

void setUp(void) {}

void tearDown(void) {}

void test_new_free_validation_and_null_guards(void) {
  priority_q_T q = NULL;
  void *out = NULL;
  u32 sz = 999;

  TEST_ASSERT_EQUAL_INT(-1, gen_priority_q_new(NULL, 4, cmp_task_higher_prio));
  TEST_ASSERT_EQUAL_INT(-1, gen_priority_q_new(&q, 0, cmp_task_higher_prio));
  TEST_ASSERT_EQUAL_INT(-1, gen_priority_q_new(&q, 4, NULL));
  TEST_ASSERT_NULL(q);

  TEST_ASSERT_EQUAL_INT(-1, gen_priority_q_push(NULL, &t_low));
  TEST_ASSERT_EQUAL_INT(-1, gen_priority_q_pop(NULL, &out));
  TEST_ASSERT_EQUAL_INT(-1, gen_priority_q_peek(NULL, &out));
  TEST_ASSERT_EQUAL_INT(-1, gen_priority_q_size(NULL, &sz));
  TEST_ASSERT_EQUAL_INT(-1, gen_priority_q_free(NULL));

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_new(&q, 4, cmp_task_higher_prio));
  TEST_ASSERT_NOT_NULL(q);
  TEST_ASSERT_EQUAL_INT(-1, gen_priority_q_peek(q, NULL));
  TEST_ASSERT_EQUAL_INT(-1, gen_priority_q_size(q, NULL));

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_free(q));
}

void test_empty_queue_peek_pop_and_size(void) {
  priority_q_T q = NULL;
  void *out = NULL;
  u32 sz = 999;

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_new(&q, 4, cmp_task_higher_prio));
  TEST_ASSERT_NOT_NULL(q);

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_size(q, &sz));
  TEST_ASSERT_EQUAL_UINT32(0, sz);

  TEST_ASSERT_EQUAL_INT(-1, gen_priority_q_peek(q, &out));
  TEST_ASSERT_EQUAL_INT(-1, gen_priority_q_pop(q, &out));

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_free(q));
}

void test_push_peek_and_pop_priority_order(void) {
  priority_q_T q = NULL;
  void *peeked = NULL;
  void *popped = NULL;
  u32 sz = 0;

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_new(&q, 4, cmp_task_higher_prio));
  TEST_ASSERT_NOT_NULL(q);

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_push(q, &t_low));
  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_push(q, &t_high));
  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_push(q, &t_mid));
  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_push(q, &t_top));

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_size(q, &sz));
  TEST_ASSERT_EQUAL_UINT32(4, sz);

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_peek(q, &peeked));
  TEST_ASSERT_EQUAL_PTR(&t_top, peeked);

  /* Peek leaves queue size unchanged. */
  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_size(q, &sz));
  TEST_ASSERT_EQUAL_UINT32(4, sz);

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_pop(q, &popped));
  TEST_ASSERT_EQUAL_PTR(&t_top, popped);

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_pop(q, &popped));
  TEST_ASSERT_EQUAL_PTR(&t_high, popped);

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_pop(q, &popped));
  TEST_ASSERT_EQUAL_PTR(&t_mid, popped);

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_pop(q, &popped));
  TEST_ASSERT_EQUAL_PTR(&t_low, popped);

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_size(q, &sz));
  TEST_ASSERT_EQUAL_UINT32(0, sz);
  TEST_ASSERT_EQUAL_INT(-1, gen_priority_q_pop(q, &popped));

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_free(q));
}

void test_capacity_limit_and_interleaved_ops(void) {
  priority_q_T q = NULL;
  void *popped = NULL;

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_new(&q, 2, cmp_task_higher_prio));
  TEST_ASSERT_NOT_NULL(q);

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_push(q, &t_low));
  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_push(q, &t_high));
  TEST_ASSERT_EQUAL_INT(-1, gen_priority_q_push(q, &t_top));

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_pop(q, &popped));
  TEST_ASSERT_EQUAL_PTR(&t_high, popped);

  /* Re-push into freed capacity. */
  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_push(q, &t_top));

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_pop(q, &popped));
  TEST_ASSERT_EQUAL_PTR(&t_top, popped);

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_pop(q, &popped));
  TEST_ASSERT_EQUAL_PTR(&t_low, popped);

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_free(q));
}

void test_cmp_returns_null_on_push(void) {
  priority_q_T q = NULL;

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_new(&q, 4, cmp_return_null));
  TEST_ASSERT_NOT_NULL(q);

  /* Single element needs no comparison. */
  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_push(q, &t_low));

  /* Second push triggers sift-up comparison and fails. */
  TEST_ASSERT_EQUAL_INT(-1, gen_priority_q_push(q, &t_high));

  TEST_ASSERT_EQUAL_INT(0, gen_priority_q_free(q));
}

int main(void) {
  UNITY_BEGIN();
  RUN_TEST(test_new_free_validation_and_null_guards);
  RUN_TEST(test_empty_queue_peek_pop_and_size);
  RUN_TEST(test_push_peek_and_pop_priority_order);
  RUN_TEST(test_capacity_limit_and_interleaved_ops);
  RUN_TEST(test_cmp_returns_null_on_push);
  return UNITY_END();
}
