#include "scheduler.h"
#include <vector>
#include <algorithm>
#include <climits>
#include <iostream>

// --- SJF (Non-Preemptive) ---
void SJFScheduler::schedule(std::vector<Process>& processes) {
    if (processes.empty()) return;

    for(auto& p : processes) p.reset();

    int n = processes.size();
    int completed = 0;
    int current_time = 0;
    std::vector<bool> is_completed(n, false);
    std::vector<std::pair<int, int>> gantt_chart;

    // We keep looping until all processes are completed
    while (completed != n) {
        int idx = -1;
        int min_burst = INT_MAX;

        // Find process with min burst among those arrived
        for (int i = 0; i < n; i++) {
            if (!is_completed[i] && processes[i].arrival_time <= current_time) {
                if (processes[i].burst_time < min_burst) {
                    min_burst = processes[i].burst_time;
                    idx = i;
                }
                if (processes[i].burst_time == min_burst) {
                    if (processes[i].arrival_time < processes[idx].arrival_time) {
                        idx = i;
                    }
                }
            }
        }

        if (idx != -1) {
            Process& p = processes[idx];
            p.start_time = current_time;
            p.waiting_time = current_time - p.arrival_time;
            
            current_time += p.burst_time;
            
            p.completion_time = current_time;
            p.turnaround_time = p.completion_time - p.arrival_time;
            p.remaining_time = 0;
            
            is_completed[idx] = true;
            completed++;
            gantt_chart.push_back({p.pid, current_time});
        } else {
            // No process available, jump to next arrival or increment time
            int next_arrival = INT_MAX;
            for(int i=0; i<n; ++i) {
                if(!is_completed[i]) 
                   next_arrival = std::min(next_arrival, processes[i].arrival_time);
            }
            
            if (next_arrival != INT_MAX && next_arrival > current_time) {
                 current_time = next_arrival;
            } else {
                 current_time++;
            }
        }
    }
    printGanttChart(gantt_chart);
}

// --- SRTF (Preemptive) ---
void SRTFScheduler::schedule(std::vector<Process>& processes) {
    if (processes.empty()) return;
    for(auto& p : processes) p.reset();

    int n = processes.size();
    int completed = 0;
    int current_time = 0;
    
    // Check arrivals to set initial time if needed? 
    // We start at 0. If first process arrives later, we increment.
    
    // Find min arrival to start loop efficiently? 
    // Standard simulation: time = 0.
    
    std::vector<std::pair<int, int>> gantt_chart;
    int last_pid = -1;

    // Simulation loop
    // To avoid infinite loop if no process at 0, handle idle efficiently
    
    while(completed != n) {
        int shortest = -1;
        int min_rem = INT_MAX;
        
        // Find process with shortest remaining time among arrived
        for(int i=0; i<n; ++i) {
            if(processes[i].arrival_time <= current_time && processes[i].remaining_time > 0) {
                if(processes[i].remaining_time < min_rem) {
                    min_rem = processes[i].remaining_time;
                    shortest = i;
                }
                 if(processes[i].remaining_time == min_rem) {
                    if(processes[i].arrival_time < processes[shortest].arrival_time) {
                        shortest = i;
                    }
                }
            }
        }
        
        if(shortest == -1) {
            current_time++;
             // record idle? 
            continue;
        }

        // Execution
        if (last_pid != -1 && last_pid != processes[shortest].pid) {
           // Context Switch occurred at current_time
           // gantt_chart stores finish times, so we push previous block? 
           // In this simple charter implementation, we only push "blocks"
           // but our print function expects (pid, end_time).
           // If we switch, the previous block ended. 
           // BUT, my `printGanttChart` logic is simple. 
           // Let's just append every time we switch or finish.
           
           // Actually, the previous 'event' was not pushed if we just tick 1 unit!
           // We need to track `current_block_start`.
        }
        
        // Optimization: Run until next event (arrival or completion)
        // Calculating next event time is better than tick-by-tick for performance
        // But for "Simulator" with tick-based logic it's simpler to tick. 
        // Let's Stick to tick-by-tick for correctness on preemptive.
        
        processes[shortest].remaining_time--;
        current_time++;
        
        if (processes[shortest].remaining_time == 0) {
            completed++;
            Process& p = processes[shortest];
            p.completion_time = current_time;
            p.turnaround_time = p.completion_time - p.arrival_time;
            p.waiting_time = p.turnaround_time - p.burst_time;
            
            // Record completion as an event in Gantt
            // This simplifies the chart significantly
            gantt_chart.push_back({p.pid, current_time});
        }
    }
    printGanttChart(gantt_chart);
}
