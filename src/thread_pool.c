/* thread_pool.c — Thread Pool implementation
 *
 * Implement the functions below. Each function has a description in
 * the header file (include/thread_pool.h).
 *
 * Suggested implementation order:
 *   1. queue_init / queue_destroy
 *   2. queue_push / queue_pop
 *   3. worker thread function (static, runs in a loop)
 *   4. pool_create / pool_destroy
 *   5. pool_submit
 *   6. pool_wait / pool_pending / pool_active
 *
 * Key concepts: pthread_mutex_lock/unlock, pthread_cond_wait/signal/broadcast,
 *               pthread_create/join
 */

#include "thread_pool.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void queue_init(WorkQueue* q) {
    /* TODO: Initialize the work queue */
    (void)q;
}

void queue_destroy(WorkQueue* q) {
    /* TODO: Free remaining items, destroy mutex/cond */
    (void)q;
}

int queue_push(WorkQueue* q, work_fn function, void* arg) {
    /* TODO: Add work item to tail of queue */
    (void)q;
    (void)function;
    (void)arg;
    return -1;
}

WorkItem* queue_pop(WorkQueue* q, bool* shutdown) {
    /* TODO: Remove work item from head, block if empty */
    (void)q;
    (void)shutdown;
    return NULL;
}

ThreadPool* pool_create(int num_threads) {
    /* TODO: Allocate pool, init queue, start worker threads */
    (void)num_threads;
    return NULL;
}

void pool_destroy(ThreadPool* pool) {
    /* TODO: Signal shutdown, join threads, free resources */
    (void)pool;
}

int pool_submit(ThreadPool* pool, work_fn function, void* arg) {
    /* TODO: Push work onto the queue */
    (void)pool;
    (void)function;
    (void)arg;
    return -1;
}

void pool_wait(ThreadPool* pool) {
    /* TODO: Block until queue empty and no active workers */
    (void)pool;
}

int pool_pending(const ThreadPool* pool) {
    /* TODO: Return queue count */
    (void)pool;
    return 0;
}

int pool_active(const ThreadPool* pool) {
    /* TODO: Return active worker count */
    (void)pool;
    return 0;
}
