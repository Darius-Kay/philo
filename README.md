
*This project has been created as part of the 42 curriculum by dakaymak.*

# Philosophers

## Description

`philo` is a 42 project designed to introduce concurrent programming using POSIX threads and mutexes.

The project simulates philosophers sitting around a table. Each philosopher repeatedly:

* Takes two forks.
* Eats.
* Sleeps.
* Thinks.
* Repeats until a philosopher dies or every philosopher has eaten the required number of times.

The main goal is to understand and correctly manage:

* Threads with `pthread`.
* Mutexes and shared resources.
* Race conditions.
* Synchronization between threads.
* Timing and timestamps.
* Death detection through a monitoring thread.

Each fork is represented by a mutex, and philosophers use these mutexes to safely access the shared forks.

## Instructions

### Compilation

Compile the project using:

```bash
make
```

To remove object files:

```bash
make clean
```

To remove object files and the executable:

```bash
make fclean
```

To rebuild everything:

```bash
make re
```

### Execution

```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

Arguments:

| Argument                                    | Description                                      |
| ------------------------------------------- | ------------------------------------------------ |
| `number_of_philosophers`                    | Number of philosophers and forks                 |
| `time_to_die`                               | Maximum time a philosopher can go without eating |
| `time_to_eat`                               | Time spent eating                                |
| `time_to_sleep`                             | Time spent sleeping                              |
| `number_of_times_each_philosopher_must_eat` | Optional meal limit                              |

All time values are expressed in milliseconds.

### Example

```bash
./philo 5 800 200 200
```

With a meal limit:

```bash
./philo 5 800 200 200 5
```

The program prints each philosopher's actions with a timestamp, philosopher ID, and action.

## Technical Choices

### Threads

Each philosopher runs in its own `pthread` thread. A separate monitor thread checks whether a philosopher has exceeded `time_to_die` or whether the required meal count has been reached.

### Mutexes

Forks are protected by mutexes so that two philosophers cannot use the same fork simultaneously.

Additional mutexes protect:

* Printing to the terminal.
* The global stop condition.
* Each philosopher's meal information.

### Monitoring

The monitor periodically checks each philosopher's `last_meal` timestamp.

A philosopher dies when the elapsed time since their last meal reaches `time_to_die`.

### Synchronization

Philosophers use different fork acquisition orders depending on their ID to reduce the possibility of deadlock. Timing is also used to avoid having all philosophers repeatedly compete for forks at exactly the same moment.

## Resources

The main resources used to understand and implement this project were:

* POSIX `pthread` documentation, especially `pthread_create`, `pthread_join`, `pthread_mutex_init`, `pthread_mutex_lock`, `pthread_mutex_unlock`, and `pthread_mutex_destroy`.
* `gettimeofday(2)` documentation for measuring elapsed time.
* `usleep(3)` documentation for implementing the project's timing requirements.
* The 42 Philosophers subject and project requirements.
* Tutorials and explanations about threads, mutexes, race conditions, deadlocks, starvation, and synchronization.

### AI Usage

AI was used as a learning and debugging aid during the project.

It was mainly used to:

* Explain concepts that were new in the Philosophers project, such as threads, mutexes, data races, deadlocks, starvation, and monitoring.
* Explain how `pthread_create`, `pthread_join`, mutexes, and `gettimeofday` work.
* Review the project's data structures and synchronization design.
* Analyze execution traces and identify synchronization and starvation problems.
* Help reason about philosopher scheduling and timing.
* Suggest tests and stress-test scenarios.
* Review parts of the implementation and identify potential synchronization issues.
* Writing this README.
