# Introduction 
Unify interface cross-platform System Service Library (SSI), include following functions on FreeRTOS and POSIX (Linux, Android and MacOS).
1. Thread
2. Mutex
3. Memory (malloc, free)
4. Event  (pthred_cond on POSIX)
5. Time
6. 2 levels Multi-Timer
7. Fast Bi-directional list (not thread safe)

# Features
1. Thread: General thread operations, not support suspend and resume on POSIX.
2. Mutex: General mutex operations, support lock with timeout.
3. Event: Same as FreeRTOS event, support wait with timeout.
4. Timer: 
   1. Create, Delete, Start, Stop
   2. Built-in timer source (Thread with sleep) or external timer source (e.g. hardware timer)
   3. Start with STANDBY (one shot) or CYCLE (repeated) modes.
   4. Stop at any time.
   5. Create any number of timers in one thread
   6. Operate same timer in any thread
5. Bilist: 
   1. Inert at head, tail, or anywhere
   2. Delete any node
   3. Get head and tail
   4. Get size
   5. Get next or prev of any node
   6. Pop head and tail
   7. Get the list of node
   8. Delete a node without specified list
   
# Test
All functions have been tested with a bilist and a timer pressure test.
bilist pressure test: 2.5 millions (500 threads with 5000 nodes per thread) nodes with random insert/append/delete operations.
timer pressure test: 10000 timers (100 threads with 100 timers per thread) with random start time and length.

# Usage (verify test code)
Clone code

Run following commands
```
cd ossi
cmake --preset=linux-debug
cmake --build --preset=linux-debug
./build/linux-debug/test/timer_pressure_test
./build/linux-debug/test/bilist_pressure_test
```

The test apps can be debugged in VSCode.