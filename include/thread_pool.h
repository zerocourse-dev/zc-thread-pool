/* thread_pool.h — Thread Pool (OS Project 2)
 *
 * A fixed-size thread pool with a mutex-protected work queue.
 * Worker threads pull tasks from the queue and execute them.
 */

#ifndef THREAD_POOL_H
#define THREAD_POOL_H

#include <pthread.h>
#include <stdbool.h>
#include <stddef.h>

/* ── Work item ── */
typedef void (*work_fn)(void* arg);

typedef struct WorkItem {
    work_fn          function;   /* Function to execute */
    void*            arg;        /* Argument to pass */
    struct WorkItem* next;       /* Next item in queue */
} WorkItem;

/* ── Work queue (linked list, mutex-protected) ── */
typedef struct {
    WorkItem*       head;
    WorkItem*       tail;
    int             count;
    pthread_mutex_t mutex;
    pthread_cond_t  not_empty;  /* Signal when work is available */
} WorkQueue;

/* ── Thread pool ── */
typedef struct {
    pthread_t*   threads;       /* Array of worker threads */
    int          thread_count;  /* Number of workers */
    WorkQueue    queue;         /* Shared work queue */
    bool         shutdown;      /* Set to true to stop workers */
    int          active_count;  /* Number of threads currently executing work */
    pthread_mutex_t active_mutex;
    pthread_cond_t  all_idle;   /* Signaled when active_count reaches 0 */
} ThreadPool;

/* ── Queue operations ── */

/* Initialize a work queue.
 * Sets up mutex and condition variable, initializes head/tail/count.
 */
void queue_init(WorkQueue* q);

/* Destroy a work queue.
 * Frees any remaining work items, destroys mutex and condition variable.
 */
void queue_destroy(WorkQueue* q);

/* Push a work item onto the queue (tail).
 * Thread-safe. Signals the not_empty condition variable.
 * Returns 0 on success, -1 on failure.
 */
int queue_push(WorkQueue* q, work_fn function, void* arg);

/* Pop a work item from the queue (head).
 * Thread-safe. Blocks (waits on condition variable) until work is available
 * or shutdown is signaled.
 * Returns the WorkItem on success, NULL if shutting down.
 */
WorkItem* queue_pop(WorkQueue* q, bool* shutdown);

/* ── Thread pool operations ── */

/* Create a thread pool with the given number of worker threads.
 * Returns a pointer to the pool on success, NULL on failure.
 */
ThreadPool* pool_create(int num_threads);

/* Destroy the thread pool.
 * Signals shutdown, joins all threads, frees resources.
 */
void pool_destroy(ThreadPool* pool);

/* Submit work to the thread pool.
 * The function will be called with arg by one of the worker threads.
 * Returns 0 on success, -1 on failure.
 */
int pool_submit(ThreadPool* pool, work_fn function, void* arg);

/* Wait until all submitted work has been completed.
 * Blocks until the queue is empty AND no workers are actively executing.
 */
void pool_wait(ThreadPool* pool);

/* Get the number of pending items in the queue. */
int pool_pending(const ThreadPool* pool);

/* Get the number of threads currently executing work. */
int pool_active(const ThreadPool* pool);

#endif /* THREAD_POOL_H */
