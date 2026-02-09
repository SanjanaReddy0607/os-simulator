#include "scheduler.h"
#include <queue>
#include <iostream>

RoundRobinScheduler::RoundRobinScheduler(int quantum) : time_quantum(quantum) {}

void RoundRobinScheduler::schedule(std::vector<Process>& processes) {
    if (processes.empty()) return;
    for(auto& p : processes) p.reset();

    std::queue<int> ready_queue;
    std::vector<bool> in_queue(processes.size(), false);
    std::vector<std::pair<int, int>> gantt_chart;
    
    int current_time = 0;
    int completed = 0;
    int n = processes.size();

    // Sort by arrival time to manage initial queue population
    // We use indices to refer to original vector
    std::vector<int> p_indices(n);
    for(int i=0; i<n; ++i) p_indices[i] = i;
    std::sort(p_indices.begin(), p_indices.end(), [&](int a, int b){
        if(processes[a].arrival_time != processes[b].arrival_time)
            return processes[a].arrival_time < processes[b].arrival_time;
        return processes[a].pid < processes[b].pid;
    });

    int arrival_marker = 0; // index in p_indices
    
    // Initial load
    while(arrival_marker < n && processes[p_indices[arrival_marker]].arrival_time <= current_time) {
        ready_queue.push(p_indices[arrival_marker]);
        in_queue[p_indices[arrival_marker]] = true;
        arrival_marker++;
    }

    while (completed < n) {
        if (ready_queue.empty()) {
            // Jump time to next arrival
             if (arrival_marker < n) {
                current_time = processes[p_indices[arrival_marker]].arrival_time;
                while(arrival_marker < n && processes[p_indices[arrival_marker]].arrival_time <= current_time) {
                    ready_queue.push(p_indices[arrival_marker]);
                    in_queue[p_indices[arrival_marker]] = true;
                    arrival_marker++;
                }
            } else {
                 // Should be done if completed < n check holds
                 break;
            }
        }
        
        int idx = ready_queue.front();
        ready_queue.pop();
        
        // Run process
        int burst = std::min(time_quantum, processes[idx].remaining_time);
        
        if (processes[idx].start_time == -1) {
            processes[idx].start_time = current_time;
        }

        // Before updating time, check if we need to account for arrivals during this burst?
        // Standard RR: We execute the burst, THEN new arrivals are added, THEN current process is re-queued.
        
        current_time += burst;
        processes[idx].remaining_time -= burst;
        
        // Add new arrivals
        while(arrival_marker < n && processes[p_indices[arrival_marker]].arrival_time <= current_time) {
            // Only add if not already added/completed? 
            // Logic: standard RR adds newly arrived processes to back of queue
            // BEFORE re-adding the current process if it's not done.
            if (!in_queue[p_indices[arrival_marker]]) {
                ready_queue.push(p_indices[arrival_marker]);
                in_queue[p_indices[arrival_marker]] = true;
            }
            arrival_marker++;
        }
        
        if (processes[idx].remaining_time > 0) {
            ready_queue.push(idx);
        } else {
            completed++;
            processes[idx].completion_time = current_time;
            processes[idx].turnaround_time = processes[idx].completion_time - processes[idx].arrival_time;
            processes[idx].waiting_time = processes[idx].turnaround_time - processes[idx].burst_time;
        }
        
        gantt_chart.push_back({processes[idx].pid, current_time});
    }
    
    printGanttChart(gantt_chart);
}
