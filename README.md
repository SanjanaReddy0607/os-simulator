# Linux-Inspired Process Scheduler and Memory Management Simulator

A comprehensive, modular C++ simulation of Operating System internals, focusing on CPU scheduling algorithms and Paging-based memory management. This project demonstrates core OS concepts, multithreading using pthreads, and performance optimization techniques.

## Features

### 1. Process Scheduler Module
Simulates CPU scheduling with detailed metrics and Gantt charts.
- **FCFS (First Come First Serve)**: Non-preemptive, simple queue-based scheduling.
- **SJF (Shortest Job First)**: Non-preemptive, minimizes average waiting time.
- **SRTF (Shortest Remaining Time First)**: Preemptive version of SJF, highly responsive.
- **Round Robin (RR)**: Preemptive, time-slice based scheduling for fairness.

### 2. Memory Management Module
Simulates page replacement strategies in a constrained memory environment.
- **FIFO (First In First Out)**: Simple queue replacement.
- **LRU (Least Recently Used)**: Tracks usage history to replace least recently used pages.
- **Optimal**: Theoretical algorithm that replaces the page that will not be used for longest time (requires future knowledge).

### 3. File-Based Configuration
- **Parses `config.txt`**: Run simulations with custom data without recompiling.
- **Flexible Input**: Configure Processes, Memory Frames, and Reference Strings easily.

### 4. Deadlock Avoidance Module
- **Banker's Algorithm**: Implements the classic algorithm to detect safe/unsafe states.
- **Resource Tracking**: Manages Allocation, Max Claim, and Available matrices.
- **Safety Sequence**: Outputs the safe execution order if one exists.

### 5. Concurrency
- Uses **pthreads** to run the Scheduler, Memory, and Deadlock simulations concurrently.


## Architecture

```text
+-------------------+       +-------------------+
|   Main Application|       |    Configuration  |
|      (main.cpp)   |<------|  (Input Process/  |
+-------------------+       |   Reference Str)  |
          |
          v
   +------+------+
   |             | (pthreads)
   v             v
+-----------+ +-----------+
| Scheduler | | Memory Mgr|
|  Thread   | |  Thread   |
+-----------+ +-----------+
     |             |
     v             v
+-----------+ +-----------+
| Algorithms| | Algorithms|
| - FCFS    | | - FIFO    |
| - SJF     | | - LRU     |
| - RR      | | - Optimal |
+-----------+ +-----------+
     |             |
     +------+------+
            |
            v
     +--------------+
     | Shared Output| (Mutex Protected)
     |    (cout)    |
     +--------------+
```

## Folder Structure

```
os_simulator/
├── scheduler/          # Scheduler implementations
│   ├── fcfs.cpp
│   ├── sjf.cpp         # Includes SJF and SRTF
│   ├── round_robin.cpp
│   └── scheduler.h     # Scheduler Interface & Process Struct
├── memory/             # Memory management implementations
│   ├── fifo.cpp
│   ├── lru.cpp
│   ├── optimal.cpp
│   └── memory.h        # MemoryManager Interface
├── utils/              # Helper utilities
│   ├── metrics.cpp
│   ├── parser.cpp
│   └── utils.h
├── main.cpp            # Entry point & Multithreading logic
└── Makefile            # Build script
```

## Prerequisites

- **C++ Compiler**: GCC/G++ supporting C++17 (for `std::make_unique` etc).
- **Make**: For building automatically.
- **Pthreads**: POSIX Threads library (default on Linux/macOS; requires MinGW/pthreads-w32 on Windows).

## specific for Windows (WSL)

Since this is a Linux-based simulator, the **best way** to run it on Windows is using **WSL (Windows Subsystem for Linux)**.

1.  **Open a terminal** (PowerShell, Command Prompt, or VS Code terminal).
2.  **Navigate to the project folder**:
    ```powershell
    cd os_simulator
    ```
3.  **Build using WSL**:
    ```powershell
    wsl make
    ```
4.  **Run the simulator**:
    ```powershell
    wsl ./os_simulator_app config.txt
    ```
    *(Note: The output binary is a Linux ELF executable, so you must run it via `wsl`)*.


## Performance & Complexity Analysis

### Scheduler
- **FCFS**: O(N log N) due to initial sorting by arrival time.
- **SJF/SRTF**: O(N^2) generally, or O(N log N) with efficient priority queues. Implemented here with O(N^2) scan for clarity and correctness with updating priorities.
- **Round Robin**: O(N) per round, total complexity depends on total burst time / quantum.

### Memory
- **FIFO**: O(1) per access using Queue + Hash Set.
- **LRU**: O(1) per access using Doubly Linked List + Hash Map (classic efficient implementation).
- **Optimal**: O(F * K) where F is frames and K is future lookahead. This is computationally expensive but provides the theoretical lower bound for page faults.

## Design Decisions
- **Polymorphism**: Used abstract base classes (`Scheduler`, `MemoryManager`) to allow easy extension of new algorithms.
- **Modular Design**: Separated concerns into `scheduler`, `memory`, and `utils` to mimic enterprise-grade project structure.
- **Thread Safety**: Output is synchronized to prevent garbled text when both simulations run simultaneously.

## Future Improvements
- Add File I/O for large datasets.
- Implement a graphical visualization of the Gantt chart.
- Add support for Multilevel Feedback Queue (MLFQ) scheduling.
