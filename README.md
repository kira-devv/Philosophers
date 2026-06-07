# Philosophers

A simulation of the classic **Dining Philosophers** problem — a concurrency challenge where philosophers sit at a round table, think, pick up forks, eat, and occasionally die of starvation if not fed in time.

This project is part of the **42 School** curriculum and is implemented in **C**, with two versions:

- `philo/` — uses **threads** and **mutexes**
- `philo_bonus/` — uses **processes** and **semaphores**

---

## The Problem

- N philosophers sit at a round table with N forks between them.
- Each philosopher needs **two forks** to eat.
- They cycle through: **thinking → eating → sleeping**.
- If a philosopher goes too long without eating, they **die**.
- No deadlocks. No data races. No philosopher should starve.

---

## Arguments

```
./philo <num_philosophers> <time_to_die> <time_to_eat> <time_to_sleep> [num_times_each_must_eat]
```

| Argument | Description |
|---|---|
| `num_philosophers` | Number of philosophers (1–200) |
| `time_to_die` | Time in ms before a philosopher dies without eating |
| `time_to_eat` | Time in ms a philosopher spends eating |
| `time_to_sleep` | Time in ms a philosopher spends sleeping |
| `num_times_each_must_eat` | *(Optional)* Simulation ends when all philosophers eat this many times |

---

## Getting Started

### Clone the repo

```bash
git clone https://github.com/kira-leet/Philosophers.git
cd philosophers
```

### Build & run — mandatory (threads)

```bash
cd philo
make
./philo 5 800 200 200
```

### Build & run — bonus (processes)

```bash
cd philo_bonus
make
./philo_bonus 5 800 200 200
```

### Clean up

```bash
make clean    # remove object files
make fclean   # remove objects + binary
make re       # full rebuild
```

---

## Quick Tests

```bash
# One philosopher — should pick up one fork and die
./philo 1 800 200 200

# No one should die
./philo 5 800 200 200

# Stop after each philosopher eats 7 times
./philo 5 800 200 200 7

# Philosopher should die around 310ms
./philo 4 310 200 100
```

---

## Project Structure

```
philosophers/
├── philo/               # Mandatory — threads & mutexes
│   ├── main.c
│   ├── routine_1.c      # Simulation start, philosopher life, print
│   ├── routine_2.c      # Death monitor, meal check
│   ├── routine_3.c      # Fork logic, eat, sleep/think
│   ├── protect.c        # Init & cleanup helpers
│   ├── utils_1.c        # Time, atoi, arg validation
│   └── philo.h
│
└── philo_bonus/         # Bonus — processes & semaphores
    ├── main_bonus.c
    ├── routine_1_bonus.c
    ├── routine_2_bonus.c
    ├── routine_3_bonus.c
    ├── protect_bonus.c
    ├── utils_1_bonus.c
    └── philo_bonus.h
```

---

## Author

**Ahmed Alaoui** — 42 School Student
📧 ahalaoui@student.42.fr

Found a bug or have feedback? Feel free to open an issue or reach out directly.
