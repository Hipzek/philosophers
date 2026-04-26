*This project has been created as part of the 42 curriculum by hbelleuv.*

# Philosophers

**Philosophers** is a multithreading project written in C.  
Its goal is to simulate the classical *Dining Philosophers Problem* using threads and mutexes.

## Description

In this project, one or more philosophers sit around a table with a fork between each pair of philosophers.  
Each philosopher alternates between three actions:

- eating
- sleeping
- thinking

To eat, a philosopher must take both the left and right forks.  
The simulation must stop if a philosopher dies because they did not eat in time, or when every philosopher has eaten enough times if the optional argument is provided. 

This project is an introduction to:

- threads
- mutexes
- concurrent programming
- synchronization issues
- race condition prevention

## Instructions

The program takes the following arguments:

```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

## Compilation
To compile the project, run : 
`make`

You can aslo use :
* `make clean`
* `make fclean`
* `make re`

## Resources
- I use this website [median](https://medium.com/@ruinadd/philosophers-42-guide-the-dining-philosophers-problem-893a24bc0fe2), to understand the purpose of the project.
- Advice and reviews from peers.
- IA was used, to test my code.
