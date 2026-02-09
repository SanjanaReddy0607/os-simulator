#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <vector>
#include <string>
#include <iostream>
#include <algorithm>
#include <queue>
#include <map>

// Represents a Process Control Block (PCB)
struct Process {
    int pid;
    int arrival_time;
    int burst_time;
    int priority;
    
    // Execution state
    int remaining_time;
    int start_time = -1;
    int completion_time = 0;
    int waiting_time = 0;
    int turnaround_time = 0;
    
    // Helper to reset state for multiple runs
    void reset() {
        remaining_time = burst_time;
        start_time = -1;
        completion_time = 0;
        waiting_time = 0;
        turnaround_time = 0;
    }
};

// Scheduler Interface
class Scheduler {
public:
    virtual ~Scheduler() = default;
    virtual void schedule(std::vector<Process>& processes) = 0;
    virtual std::string getName() const = 0;

protected:
    void printGanttChart(const std::vector<std::pair<int, int>>& timeline) const {
        std::cout << "\n[ " << getName() << " Gantt Chart ]\n";
        std::cout << "|";
        for (const auto& event : timeline) {
            std::cout << " P" << event.first << " |";
        }
        std::cout << "\n0";
        int currentTime = 0;
        for (const auto& event : timeline) {
             // simplified time display, assumes event.second is the end time
            std::cout << "    " << event.second;
        }
        std::cout << "\n";
    }
};

// Concrete Algorithms
class FCFSScheduler : public Scheduler {
public:
    void schedule(std::vector<Process>& processes) override;
    std::string getName() const override { return "First Come First Serve (FCFS)"; }
};

class SJFScheduler : public Scheduler {
public:
    void schedule(std::vector<Process>& processes) override;
    std::string getName() const override { return "Shortest Job First (Non-Preemptive)"; }
};

class SRTFScheduler : public Scheduler {
public:
    void schedule(std::vector<Process>& processes) override;
    std::string getName() const override { return "Shortest Remaining Time First (Preemptive)"; }
};

class RoundRobinScheduler : public Scheduler {
    int time_quantum;
public:
    RoundRobinScheduler(int quantum);
    void schedule(std::vector<Process>& processes) override;
    std::string getName() const override { return "Round Robin (RR) Q=" + std::to_string(time_quantum); }
};

#endif // SCHEDULER_H
