#include "scheduler.h"
#include <algorithm>
#include <iostream>

void FCFSScheduler::schedule(std::vector<Process>& processes) {
    if (processes.empty()) return;

    // Reset process states for a clean run
     for(auto& p : processes) p.reset();

    // Sort by arrival time
    std::sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        if (a.arrival_time != b.arrival_time)
            return a.arrival_time < b.arrival_time;
        return a.pid < b.pid;
    });

    int current_time = 0;
    std::vector<std::pair<int, int>> gantt_chart; // pid, finish_time

    for (auto& p : processes) {
        if (current_time < p.arrival_time) {
            current_time = p.arrival_time; // Idle CPU
        }

        p.start_time = current_time;
        p.waiting_time = p.start_time - p.arrival_time;
        
        // Execute process
        current_time += p.burst_time;
        
        p.completion_time = current_time;
        p.turnaround_time = p.completion_time - p.arrival_time;
        p.remaining_time = 0;

        gantt_chart.push_back({p.pid, current_time});
    }

    printGanttChart(gantt_chart);
}
