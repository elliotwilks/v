*This project has been created as part of the 42 curriculum by ewilks.*

# Philosophers

## Description

The **Philosophers** project is a concurrency and multithreading project from the 42 curriculum.

The goal is to solve the classic **Dining Philosophers Problem** using C and POSIX threads (`pthread`). Multiple philosophers sit around a table, each needing two forks to eat. Philosophers alternate between eating, sleeping, and thinking while sharing a limited number of forks.

The main challenge is to correctly manage shared resources and synchronization while avoiding:

* Deadlocks
* Data races
* Starvation
* Incorrect timing
* Unsafe access to shared data

Each philosopher is represented by a thread, while mutexes are used to protect the forks and other shared resources.

The program monitors the philosophers and terminates when a philosopher dies from starvation or, when specified, after every philosopher has eaten the required number of times.

## Instructions

### Compilation

The project includes a `Makefile`. To compile the mandatory part, run:

```bash
make
```

To remove object files:

```bash
make clean
```

To remove all compiled files:

```bash
make fclean
```

To recompile from scratch:

```bash
make re
```

### Execution

Run the program with:

```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

Arguments:

| Argument                                    | Description                                                   |
| ------------------------------------------- | ------------------------------------------------------------- |
| `number_of_philosophers`                    | Number of philosophers and forks                              |
| `time_to_die`                               | Time in milliseconds before a philosopher dies without eating |
| `time_to_eat`                               | Time in milliseconds a philosopher spends eating              |
| `time_to_sleep`                             | Time in milliseconds a philosopher spends sleeping            |
| `number_of_times_each_philosopher_must_eat` | Optional number of meals required before the simulation ends  |

Example:

```bash
./philo 5 800 200 200
```

Another example using the optional meal-count argument:

```bash
./philo 5 800 200 200 7
```

## Technical Choices

The project uses:

* **C**
* **POSIX threads (`pthread`)**
* **Mutexes (`pthread_mutex_t`)**
* **`gettimeofday()`** for measuring elapsed time
* Dynamic memory allocation for philosophers and forks
* Mutex-protected access to shared data

### Deadlock Prevention

A major part of the implementation is preventing deadlocks when philosophers attempt to pick up their two forks.

Forks are acquired in a consistent order based on their fork numbers. By avoiding a circular dependency between philosophers waiting for forks, the program prevents the classic deadlock situation.

### Synchronization

Mutexes are used to ensure that shared resources are accessed safely by multiple threads.

For example, fork access is protected so that two philosophers cannot simultaneously use the same fork.

The program also synchronizes access to shared state used by the monitoring thread, such as philosopher death status and meal information.

## Resources

### Classic References

* [Dining Philosophers Problem — Wikipedia](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
* [POSIX Threads Programming — LLNL](https://hpc-tutorials.llnl.gov/posix/)
* [pthread_create — Linux man page](https://man7.org/linux/man-pages/man3/pthread_create.3.html)
* [pthread_mutex_lock — Linux man page](https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3p.html)
* [pthread_mutex_init — Linux man page](https://man7.org/linux/man-pages/man3/pthread_mutex_init.3.html)
* [gettimeofday — Linux man page](https://man7.org/linux/man-pages/man2/gettimeofday.2.html)

### 42 Resources

The project specification and subject provided by **42** were used as the primary reference for the required behaviour, arguments, restrictions, and expected implementation.

### AI Usage

AI was used as a learning and debugging aid during the development of this project.

Specifically, AI was used to:

* Explain concepts related to POSIX threads and mutexes.
* Explain memory layout, pointers, arrays of structures, and dynamic allocation in C.
* Explain race conditions and deadlocks.
* Help reason
# philosophers_v3
# v
# v
