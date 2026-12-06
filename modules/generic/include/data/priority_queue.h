/**
 * @file
 * @brief Priority Queue type and its functions.
 */

#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

#include "types.h"

typedef struct priority_q *priority_q_T;

typedef void *(*gen_cmp_T)(void *a, void *b);

/**
 * @brief Generates a priority queue
 *
 * @param q Pointer to the queue which should be generated.
 * @param max_elements Sets the maximum size of the queue.
 * @param cmp Pointer to function for comparing values. See defenition of
 * gen_cmp_T
 * @return 0 on succes and -1 on error
 */
s32 gen_priority_q_new(priority_q_T *q, u32 max_elements, gen_cmp_T cmp);

/**
 * @brief Push a value to the queue
 *
 * @param q The queue in which the value should be pushed
 * @param value The value which should be pushed
 * @return 0 on on succes and -1 on error
 */
s32 gen_priority_q_push(priority_q_T q, void *value);

/**
 * @brief Pop a value from the queue. Note that the value is not freed. The
 * pointer to the value must be freed by the caller.
 *
 * @param q The queue from which a value should be popped
 * @param value Pointer to the value
 * @return 0 on on succes and -1 on error
 */
s32 gen_priority_q_pop(priority_q_T q, void **value);

/**
 * @brief View the next element of the queue.
 *
 * @param q The queue from which a value should be peeked
 * @param value Pointer to the value
 * @return 0 on on succes and -1 on error
 */
s32 gen_priority_q_peek(priority_q_T q, void **value);

/**
 * @brief Get the size of the queue
 *
 * @param q The queue from wich size should be checked
 * @param size Pointer to the consulted size
 * @return 0 on on succes and -1 on error
 */
s32 gen_priority_q_size(priority_q_T q, u32 *size);

/**
 * @brief Free the queue. Note that the values are not freed. The pointer to the
 * value must be freed by the caller.
 *
 * @param q The queue which should be freed
 * @return 0 on on succes and -1 on error
 */
s32 gen_priority_q_free(priority_q_T q);

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // !PRIORITY_QUEUE_H
