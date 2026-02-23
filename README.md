# Thread Pool in C

A ZeroCourse project for Course 6.1: Processes and Concurrency.

## What You'll Build

Implement a fixed-size thread pool with a mutex-protected work queue. Worker threads pull tasks from a shared queue and execute them concurrently. This is the foundation of every high-performance server.

### Architecture

```
pool_submit(fn, arg)
      ↓
  [Work Queue]        ← Mutex + Condition Variable protected
      ↓
  [Worker Thread 1]   ← Loops: pop → execute → repeat
  [Worker Thread 2]
  [Worker Thread N]
```

### Functions

| Function | Description |
|----------|-------------|
| `queue_init(q)` | Initialize a work queue with mutex/condvar |
| `queue_destroy(q)` | Free remaining items, destroy sync primitives |
| `queue_push(q, fn, arg)` | Add work to tail, signal workers |
| `queue_pop(q, shutdown)` | Remove from head, block if empty |
| `pool_create(n)` | Create pool with n worker threads |
| `pool_destroy(pool)` | Signal shutdown, join threads, free all |
| `pool_submit(pool, fn, arg)` | Submit work to the pool |
| `pool_wait(pool)` | Block until all work is complete |
| `pool_pending(pool)` | Count of items waiting in queue |
| `pool_active(pool)` | Count of threads currently executing |

## Getting Started

1. Build and run the tests (they will all fail initially):
   ```bash
   make test
   ```

2. Open `src/thread_pool.c` and implement each function.

## Tips

- Start with `queue_init`/`queue_destroy`, then `queue_push`/`queue_pop`.
- `queue_pop` should `pthread_cond_wait` in a loop while `count == 0 && !shutdown`.
- The worker function (write it as a `static void* worker(void* arg)`) loops forever: pop a work item, execute it, free it. Exit when shutdown is true and queue is empty.
- `pool_wait` needs its own condition variable. Workers signal it after finishing a task when both `queue.count == 0 && active_count == 0`.
- Increment `active_count` before executing, decrement after. Protect with `active_mutex`.
- For `pool_destroy`: set `shutdown = true`, broadcast `not_empty` to wake all workers, then `pthread_join` each.

## Running Tests

```bash
make test          # Build and run all tests
make clean         # Remove build artifacts
```
