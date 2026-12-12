# Philosophers

> *I never thought philosophy would be so deadly.*
> A 42 School project about **concurrency**: threads, mutexes, processes and semaphores, explained through the **Dining Philosophers** problem.

![C](https://img.shields.io/badge/language-C-blue)
![Threads](https://img.shields.io/badge/mandatory-pthreads%20%2B%20mutexes-green)
![Processes](https://img.shields.io/badge/bonus-processes%20%2B%20semaphores-orange)
![Norm](https://img.shields.io/badge/42-Norminette-lightgrey)

---

## Table of Contents

1. [The Problem](#the-problem)
2. [Demo](#demo)
3. [Getting Started](#getting-started)
4. [Arguments](#arguments)
5. [The Logic: Philosophers and Forks](#the-logic-philosophers-and-forks)
6. [Architecture: Mandatory (threads)](#architecture-mandatory-threads)
7. [Architecture: Bonus (processes)](#architecture-bonus-processes)
8. [Core Concepts](#core-concepts)
9. [Tests and Edge Cases](#tests-and-edge-cases)
10. [What I Learned](#what-i-learned)
11. [Project Structure](#project-structure)
12. [Author](#author)

---

## The Problem

```
            🍝  P1  🍴
         🍴            🍴
        P5     TABLE     P2
         🍴            🍴
            P4   🍴   P3
```

- **N philosophers** sit at a round table, with **N forks**: one fork between each pair of neighbours.
- A philosopher needs **two forks** (left and right) to eat.
- Each philosopher repeats the cycle **eat → sleep → think**.
- If a philosopher goes `time_to_die` ms without **starting** a meal, they **die** and the simulation stops.
- Philosophers don't talk to each other and don't know when another one is about to die.

The program has to:
- never **deadlock** (everyone holding one fork and waiting forever),
- never have a **data race** (two threads touching the same memory without protection),
- avoid **starvation** (a philosopher who never gets to eat),
- report a death **within 10 ms** of it happening,
- never print anything after a death message.

---

## Demo

**Nobody dies:** `./philo 5 800 200 200`

![philo running with 5 philosophers](assets/philo_run.svg)

**A philosopher dies:** `./philo 4 310 200 100`. Philosopher 1 finishes eating at 200 ms and sleeps until 300 ms. Its neighbours are still eating, so it can't get a fork, and it dies at **310 ms** (`time_to_die`).

![philo where a philosopher dies](assets/philo_death.svg)

> These screenshots were made from real output of the program. Colours: 🟨 fork · 🟩 eating · 🟦 sleeping · 🟪 thinking · 🟥 died.

Each output line has this format:

```
<timestamp_in_ms> <philosopher_id> <action>
```

| Action | Meaning |
|---|---|
| `has taken a fork` | Picked up one fork (printed twice before eating) |
| `is eating` | Holds both forks, its `last_eat_time` is reset |
| `is sleeping` | Has put both forks back down |
| `is thinking` | Waiting to get the forks again |
| `died` | Went `time_to_die` ms without eating. The simulation ends. |

---

## Getting Started

### Requirements

- `cc` (gcc or clang) and `make`
- Linux or macOS (POSIX threads and named semaphores)

### Clone

```bash
git clone https://github.com/kira-leet/Philosophers.git
cd Philosophers
```

### Mandatory part (threads and mutexes)

```bash
cd philo
make
./philo 5 800 200 200
```

### Bonus part (processes and semaphores)

```bash
cd philo_bonus
make
./philo_bonus 5 800 200 200
```

Both programs are compiled with `-Wall -Wextra -Werror -pthread`.

### Make rules

| Rule | Effect |
|---|---|
| `make` | Build the binary |
| `make clean` | Remove the object files |
| `make fclean` | Remove the object files and the binary |
| `make re` | Rebuild from scratch |

---

## Arguments

```
./philo <number_of_philosophers> <time_to_die> <time_to_eat> <time_to_sleep> [number_of_times_each_philosopher_must_eat]
```

| Argument | Description | Rule |
|---|---|---|
| `number_of_philosophers` | Number of philosophers, and also the number of forks | 1 to 200 |
| `time_to_die` | Max ms between the start of two meals (or since the start of the program) | ≥ 1 |
| `time_to_eat` | ms spent eating, holding two forks | ≥ 1 |
| `time_to_sleep` | ms spent sleeping | ≥ 1 |
| `number_of_times_each_philosopher_must_eat` | *Optional.* The simulation stops once every philosopher has eaten this many times | ≥ 1 |

Input validation (`check_args` and `in_sim`):

```console
$ ./philo 5 800 200
Invalid number of arguments
$ ./philo 0 800 200 200
Error: Number of philosophers [1 : 200]
$ ./philo 5 -800 200 200
Error: values must be positive
$ ./philo 5 abc 200 200
Invalid argument: Not a valid Number
```

Only digits are accepted, with an optional leading `+`. A value that overflows a `long` is rejected.

---

## The Logic: Philosophers and Forks

### 1. Which forks belong to whom

Philosopher `i` (0-indexed in the code) uses:

```c
left_fork  = i;
right_fork = (i + 1) % num_philo;   // the last one wraps around to fork 0
```

```
      fork0     fork1     fork2     fork3     fork4
   P1 ─┘ └─ P2 ─┘ └─ P3 ─┘ └─ P4 ─┘ └─ P5 ─┘ └─ (back to fork0 → P1)
```

Each fork is shared by exactly **two** neighbours. That shared resource is where the problem comes from.

### 2. Why the naive approach deadlocks

If every philosopher does "take left fork, then take right fork", and they all start at the same moment:

```
P1 holds fork0 and waits for fork1
P2 holds fork1 and waits for fork2
...
P5 holds fork4 and waits for fork0  ← circular wait, so DEADLOCK
```

### 3. How this project avoids deadlock

The mandatory part combines three techniques:

**a) Resource ordering (this is what breaks the cycle).** In `take_forks()`, a philosopher always locks the **fork with the lower index first**:

```c
if (left_fork < right_fork) { first = left_fork;  second = right_fork; }
else                        { first = right_fork; second = left_fork;  }
```

For the last philosopher, `right_fork` is `0`, so they reach for fork `0` first, the same fork as philosopher 1. One of the two waits **without holding any fork**, so a circular wait can't form. This removes one of the four conditions a deadlock needs (see [Core Concepts](#core-concepts)).

**b) Staggered start (for fairness).** Even-numbered philosophers wait 1 ms before their first attempt:

```c
if (philo->id % 2 == 0)
    time_to_wait(1, philo->data);
```

So the odd philosophers eat first, the even ones eat next, and the table settles into a steady rhythm instead of everyone fighting at time 0.

**c) Thinking delay when N is odd.** With an odd number of philosophers, one of them is always left out of a round. After thinking, each philosopher waits 1 ms (`sleep_and_think`), which gives the hungriest neighbour a chance to grab the forks first. This prevents **starvation** in cases like `./philo 5 800 200 200`.

### 4. The life of one philosopher

```mermaid
stateDiagram-v2
    [*] --> Thinking: start (even ids wait 1 ms)
    Thinking --> TakingForks: lock lower fork, then higher fork
    TakingForks --> Eating: both forks held, last_eat_time = now, meals_eaten++
    Eating --> Sleeping: wait time_to_eat, unlock both forks
    Sleeping --> Thinking: wait time_to_sleep
    Thinking --> [*]: sim_run == 0
    TakingForks --> [*]: sim_run == 0 (unlock what is held)
    Eating --> Dead: monitor sees now - last_eat_time >= time_to_die
    Thinking --> Dead
    Sleeping --> Dead
    Dead --> [*]
```

Between every step the philosopher checks `is_sim_run()`, so once someone dies or everyone has eaten enough, every thread exits quickly and releases its forks.

### 5. The monitor (who decides that someone died)

A philosopher can't detect their own death while blocked on a mutex. So a separate **monitor thread** (`death_monitor`) checks every philosopher about every **100 µs**:

```
for each philosopher:
    if now - last_eat_time >= time_to_die:
        print "died"
        sim_run = 0          → every philosopher thread exits its loop
if every philosopher has meals_eaten >= nb_meals:
        sim_run = 0
```

This polling interval is what makes it possible to report a death within the 10 ms limit.

### 6. The single-philosopher case

With one philosopher there is only one fork, so eating is impossible. The philosopher takes the fork, waits `time_to_die` ms, and the monitor reports the death:

```console
$ ./philo 1 800 200 200
0 1 has taken a fork
800 1 died
```

### 7. Precise sleeping

`usleep(200000)` can oversleep by several ms, and those errors add up over time. `time_to_wait()` sleeps in short steps instead and checks the real clock each time:

```c
start = curr_time();
while (curr_time() - start < duration)
{
    if (!is_sim_run(data))   // stop early if the simulation ended
        return ;
    usleep(500);
}
```

---

## Architecture: Mandatory (threads)

### Data model (`philo.h`)

```
t_data  (shared by everyone)                 t_philo  (one per philosopher)
┌──────────────────────────────┐             ┌──────────────────────────────┐
│ num_philo, time_to_*,        │             │ id                           │
│ nb_meals, start_time         │◄────data────│ left_fork / right_fork (idx) │
│ sim_run          [data_mutex]│             │ last_eat_time   [meal_mutex] │
│ forks[N]  (pthread_mutex_t)  │             │ meals_eaten     [meal_mutex] │
│ print_mutex                  │             │ thread_id                    │
│ data_mutex                   │             └──────────────────────────────┘
│ meal_mutex                   │
│ philos[N]  ──────────────────┼──► array of t_philo
│ monitor (pthread_t)          │
└──────────────────────────────┘
```

### The mutexes and what each one protects

| Mutex | Protects | Why it's needed |
|---|---|---|
| `forks[i]` | Fork `i` | Two neighbours must never hold the same fork |
| `print_mutex` | `printf` output | Keeps lines from interleaving, and blocks output after `died` |
| `data_mutex` | `sim_run` | Written by the monitor, read by every philosopher |
| `meal_mutex` | `last_eat_time`, `meals_eaten` | Written by a philosopher, read by the monitor |

### Program flow

```mermaid
flowchart TD
    A[main] --> B[check_args: digits only]
    B --> C[in_sim: parse and check ranges]
    C --> D[in_philo: init mutexes, philosophers, fork indexes]
    D --> E[start_sim]
    E --> F[pthread_create: death_monitor]
    E --> G[pthread_create x N: life_philo]
    G --> H{is_sim_run?}
    H -- yes --> I[take_forks, eat, drop_forks, sleep_and_think]
    I --> H
    H -- no --> J[thread returns]
    F --> K{someone died or everyone ate enough?}
    K -- no, usleep 100 --> K
    K -- yes --> L[sim_run = 0]
    J --> M[pthread_join all threads]
    L --> M
    M --> N[destroy_mutex and ft_free]
```

There are **N + 1 threads**: N philosophers and 1 monitor. The main thread only creates the others, joins them, and cleans up.

---

## Architecture: Bonus (processes)

The bonus solves the same problem with **processes** instead of threads, and **named POSIX semaphores** instead of mutexes.

### What changes

| | Mandatory `philo` | Bonus `philo_bonus` |
|---|---|---|
| Philosopher | a thread (`pthread_create`) | a process (`fork()`) |
| Forks | N mutexes, one per fork | **one semaphore** with a count of N, the pile of forks in the middle of the table |
| Memory | shared by all threads | **not shared**: each child has its own copy |
| Death detection | 1 global monitor thread | 1 monitor thread **inside each child** |
| Stopping everyone | set `sim_run = 0` | parent sends `kill(pid, SIGKILL)` to every child |
| Sync primitives | `pthread_mutex_t` | `sem_open("/philo_forks")`, `/philo_print`, `/philo_meal`, `/philo_sim` |

### Forks as a semaphore

The forks are no longer left or right: they sit in a pile, and the semaphore counts how many are available.

```c
sem_wait(forks);   // take one fork  (count--, blocks at 0)
sem_wait(forks);   // take a second fork
/* eat */
sem_post(forks);   // put both back  (count++)
sem_post(forks);
```

The same even/odd staggering as the mandatory part keeps the philosophers from all grabbing one fork at the same instant.

### Process flow

```mermaid
flowchart TD
    P[parent: main] --> S[sem_open: forks=N, print=1, meal=1, sim=1]
    S --> F[fork x N]
    F --> C1[child 1: life_philo]
    F --> C2[child 2 ... N]
    C1 --> M1[monitor thread in child]
    M1 -- death detected --> D["print died (print_sem stays locked), exit(1)"]
    C1 -- ate nb_meals times --> E["exit(0)"]
    P --> W[waitpid loop]
    W -- a child exited with 1 --> K[kill every child, SIGKILL]
    W -- N children exited with 0 --> K
    K --> U[sem_close and sem_unlink, free]
```

Key points:
- When a philosopher dies, the monitor thread **does not release `print_sem`** after printing `died`. No other process can print after the death message.
- The parent reads each child's **exit status**. `1` means someone died, so it kills all the other children. When all N children exit with `0`, everyone has eaten enough.
- `sem_unlink` is called at startup **and** at cleanup, so a crashed earlier run can't leave stale semaphores behind in `/dev/shm`.

---

## Core Concepts

| Concept | Short explanation | Where it is in the code |
|---|---|---|
| **Thread** | A path of execution that shares memory with the other threads of the same process | `pthread_create` in `start_sim` |
| **Process** | An independent program with its own memory, created with `fork()` | `start_sim` (bonus) |
| **Mutex** | A lock that only one thread can hold at a time | `pthread_mutex_lock/unlock` |
| **Semaphore** | A counter: `wait` decrements it (and blocks at 0), `post` increments it. Named ones work across processes. | `sem_open`, `sem_wait`, `sem_post` |
| **Data race** | Two threads access the same memory at the same time, at least one of them writing, with no lock | Prevented by `meal_mutex` and `data_mutex` |
| **Deadlock** | Every thread waits for a resource held by another, forever | Prevented by fork ordering |
| **Starvation** | A thread is ready to run but never gets the resource | Reduced by the staggered start and the odd-N think delay |
| **Critical section** | Code that only one thread may run at a time | Everything between a `lock` and an `unlock` |
| **Busy wait / polling** | Checking a condition again and again in a loop | `time_to_wait`, `death_monitor` |

### The 4 conditions a deadlock needs (Coffman)

A deadlock can only happen if **all four** of these are true at once:

1. **Mutual exclusion**: a fork can only be held by one philosopher. *(Can't change this, it's the rules.)*
2. **Hold and wait**: a philosopher holds one fork while waiting for another.
3. **No preemption**: you can't take a fork out of someone's hand.
4. **Circular wait**: P1 waits for P2, who waits for P3 … who waits for P1.

**Ordering the forks breaks condition 4**, so a deadlock becomes impossible.

---

## Tests and Edge Cases

```bash
./philo 1 800 200 200        # dies at 800 ms (only one fork)
./philo 5 800 200 200        # nobody should die
./philo 5 800 200 200 7      # stops once everyone has eaten 7 times
./philo 4 410 200 200        # nobody should die
./philo 4 310 200 100        # a philosopher dies at ~310 ms
./philo 200 800 200 200      # stress test: nobody should die
```

Rule of thumb for whether everyone can survive:
- **even N**: `time_to_die > time_to_eat + time_to_sleep` (+ a few ms of margin)
- **odd N**: `time_to_die > 2 * time_to_eat + time_to_sleep`, because one philosopher always has to wait an extra round

### Checking for data races and leaks

```bash
# Data races (Linux)
make re FLAGS="-Wall -Wextra -Werror -pthread -fsanitize=thread -g"
./philo 5 800 200 200 5

# Thread errors and lock-order problems
valgrind --tool=helgrind ./philo 5 800 200 200 5

# Memory leaks
valgrind --leak-check=full ./philo 5 800 200 200 5
```

---

## What I Learned

- **Concurrency bugs don't fail the same way twice.** A race might show up once every 100 runs. "It worked when I ran it" proves nothing, so tools like `helgrind` and `-fsanitize=thread` are essential.
- **Every shared variable needs an owner and a lock.** Even reading `sim_run` or `last_eat_time` without a mutex is a data race. The fix was to always go through small locked getters such as `is_sim_run()`.
- **Deadlock prevention is a design decision, not a patch.** Locking forks in a fixed global order (lower index first) removes the problem entirely, instead of trying to detect and recover from it.
- **Locks should be held for as short a time as possible.** I lock, copy the value, unlock, and only then do the slow work (comparisons, printing).
- **`usleep` is not precise.** Sleeping in short steps and checking the real clock keeps the timestamps accurate over long runs.
- **Threads and processes are different models.** Threads share everything, so they need protection everywhere. Processes share nothing, so they need named semaphores and signals to coordinate. With processes, setting a "global" flag in one child does nothing to the others, which is why the parent has to `kill` them.
- **Cleanup matters.** Mutexes have to be destroyed, semaphores closed *and* unlinked, and memory freed on every exit path, including the error paths.
- **Fairness is subtle.** Avoiding deadlock is not enough: with an odd number of philosophers, the small think delay is what keeps one of them from starving.

---

## Project Structure

```
Philosophers/
├── philo/                    # Mandatory: threads and mutexes
│   ├── main.c                # Entry point, init of mutexes, philosophers, fork indexes
│   ├── routine_1.c           # start_sim, life_philo, print_status, is_sim_run
│   ├── routine_2.c           # death_monitor, check_death, check_meals, end_sim
│   ├── routine_3.c           # take_forks (ordered), eat, drop_forks, sleep_and_think
│   ├── protect.c             # in_philos, destroy_mutex, ft_free
│   ├── utils_1.c             # curr_time, time_to_wait, ft_atoi, check_args
│   ├── philo.h
│   └── Makefile
│
├── philo_bonus/              # Bonus: processes and semaphores
│   ├── main_bonus.c          # Entry point, sem_open of the 4 named semaphores
│   ├── routine_1_bonus.c     # fork/waitpid/kill orchestration, life_philo
│   ├── routine_2_bonus.c     # per-process death monitor thread
│   ├── routine_3_bonus.c     # take_forks (semaphore), eat, sleep_and_think
│   ├── protect_bonus.c       # init, sem_close and sem_unlink, free
│   ├── utils_1_bonus.c       # time and parsing helpers
│   ├── philo_bonus.h
│   └── Makefile
│
├── assets/                   # README screenshots
└── README.md
```

---

## Author

**Ahmed Alaoui**, 42 School Student
📧 ahalaoui@student.42.fr

Found a bug or have feedback? Feel free to open an issue or reach out directly.
