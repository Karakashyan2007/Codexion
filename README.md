*This project has been created as part of the 42 curriculum by akarakas.*

## Description

Codexion simulates a circular coworking hub where coders share USB dongles.
A coder needs both adjacent dongles to compile, then debugs and refactors
before requesting another pair. The simulation stops on burnout or when
all coders complete the requested number of compiles. Each coder is a
POSIX thread, and a separate monitor thread checks burnout deadlines.

FIFO and EDF use a binary min-heap on each dongle. A dongle has only two
adjacent coders, so its heap has a fixed capacity of two requests; no
dynamic heap allocation is required.

## Instructions

On a POSIX system with a C compiler, pthreads, and Make:

```sh
make
./codexion 5 1000 100 100 100 3 20 edf
./codexion 4 800 100 100 100 3 0 fifo
make clean
make fclean
make re
```

The eight required arguments, in order, are:

1. Number of coders (and dongles).
2. Milliseconds until burnout since the last compile started.
3. Compile duration in milliseconds.
4. Debug duration in milliseconds.
5. Refactor duration in milliseconds.
6. Required completed compiles per coder.
7. Dongle cooldown in milliseconds.
8. Scheduler: exactly `fifo` or `edf`.

Numbers must be non-negative integers in the signed-int range, with
positive coder count and required compile count. As an additional
resource-safety guard, allocation rejects more than 100,000 coders;
OS memory or thread limits can cause smaller configurations to fail.
Successful completion and simulated burnout are normal exit status 0.
Invalid arguments, initialization failure and thread failure return 1.

## Blocking cases handled

- **Deadlock (Coffman conditions):** Mutual exclusion is necessary to
  protect dongles. Neither a coder nor its thread waits while owning
  only one of two required dongles. Both are granted atomically.
  Dongle mutexes are always locked in increasing ID order, which
  prevents a circular mutex-wait dependency. Logical resource ownership
  lasts until the compile ends; actual mutexes are released promptly.
- **Starvation and arbitration:** Each waiting coder registers one request
  in each of its two dongle heaps, using an identical priority in both.
  FIFO compares monotonically increasing request order; EDF compares
  the absolute burnout deadline of the coder. Equal EDF deadlines use
  request arrival order, then coder ID. A coder must be first in both
  heaps and both dongles must be available. The highest-priority pending
  request therefore cannot be blocked by a lower-priority queued request
  on either of its dongles. Held dongles are released after finite compile
  durations, and cooldown expiration wakes the appropriate waiting coder.
  This prevents indefinite postponement by newer requests. Meeting all
  real-time deadlines additionally depends on the supplied durations,
  strict per-dongle arbitration, and OS scheduling.
- **Initial arbitration:** All coders become eligible at the same
  simulation start. Their equal-time initial requests are registered in
  deterministic alternating groups (IDs 1, 3, 5, ... then 2, 4, 6, ...).
  This enables non-neighboring coders to begin without unnecessary
  startup head-of-line blocking. Subsequent requests receive arrival-order
  tickets when they enter the scheduler.
- **Cooldown:** Each release sets a dongle's absolute cooldown expiration.
  A dongle cannot be granted again before that time.
- **Precise burnout detection:** The monitor sleeps on a condition
  variable until the earliest current burnout deadline or until notified.
  It calculates the deadline from the absolute last compile start.
  A coder whose deadline has already expired cannot start another compile
  to hide that burnout. OS timing and wall-clock adjustments can affect
  measurement precision; the target is the subject's 10 ms.
- **One coder:** A single coder can take its one dongle, cannot compile,
  and waits for burnout without trying to lock the same mutex twice.
- **Completion and cleanup:** Successful compile phases increment the
  respective counter. A global count tracks how many coders reached
  the required total. On burnout or successful full completion, all
  waiting threads are awakened, joined, and allocated resources freed.
  Partial initialization and thread creation failure use the same cleanup
  path; only successfully initialized synchronization objects are destroyed.
- **Log serialization:** All state logs, including burnout, are emitted
  inside the state lock and the print mutex, so no two logs interleave
  and no later state log follows the stop message.

## Thread synchronization mechanisms

The synchronization order is **state mutex → dongle mutexes in increasing
ID order → print mutex**; the print mutex is only acquired after releasing
the dongle mutexes. No code acquires a state lock while holding a dongle
or print mutex.

- `state_mutex` protects simulation state, request sequence numbers,
  last compile starts, completion counters, and condition-variable
  predicates. The monitor reads deadlines under the same lock as
  the coders update them.
- Each dongle has its own `pthread_mutex_t`, protecting its logical
  ownership, cooldown expiration and heap.
- `print_mutex` serializes `printf` output while the simulation state is
  locked. A burnout log and setting the stop flag are atomic relative to
  other state transitions.
- `event` is a `pthread_cond_t` associated with `state_mutex`. The condition
  wait releases that mutex while the thread sleeps and reacquires it
  before returning. Every wait is paired with a predicate loop, which
  handles spurious wakeups. A timed wait uses the absolute cooldown,
  phase-end, or earliest burnout deadline. Broadcasts handle both a
  resource release and simulation stop. Workers wait for the simulation
  start before using timestamps, allowing partial thread creation to
  fail safely before work begins.

For example, two neighbors cannot claim a shared dongle simultaneously:
checking both queues, checking both cooldowns and marking both owned
occurs within the same protected transaction. Likewise, the monitor
cannot observe a half-updated compile start or completion count.

The implementation uses absolute milliseconds from `gettimeofday`.
The external functions used by the C sources are permitted in the
subject, and the Makefile compiles with `cc -Wall -Wextra -Werror -pthread`.

## Resources

- POSIX manual pages: `man pthread_create`, `man pthread_join`,
  `man pthread_mutex_lock`, `man pthread_cond_wait`,
  `man pthread_cond_timedwait`, `man gettimeofday`.
- Remzi H. Arpaci-Dusseau and Andrea C. Arpaci-Dusseau,
  *Operating Systems: Three Easy Pieces*, chapters on locks,
  condition variables and concurrency bugs.
- Thomas H. Cormen, Charles E. Leiserson, Ronald L. Rivest and
  Clifford Stein, *Introduction to Algorithms*, chapter on heaps
  and priority queues.
- Codexion subject, version 1.5.

AI assistance was used to audit the existing student-written parser,
structures, resource acquisition and initialization; implement the
missing lifecycle, monitor, interruptible waits, priority queues and
scheduler; prepare the Makefile and this README; and create and run
tests, including concurrency checks and fault-injection tests. Generated
code must be reviewed and understood by the student before submission.
