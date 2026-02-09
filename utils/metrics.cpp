#include "utils.h"
#include <iostream>
#include <iomanip>

namespace Utils {

void calculateMetrics(std::vector<Process>& processes) {
    // Already calculated during scheduling usually, but can be re-verified here
    // or aggregated.
}

void printMetrics(const std::vector<Process>& processes) {
    if (processes.empty()) return;

    double total_waiting = 0;
    double total_turnaround = 0;
    
    std::cout << "\n---------------------------------------------------------";
    std::cout << "\n| PID | Arrival | Burst | Priority | Finish | Turnaround | Waiting |";
    std::cout << "\n---------------------------------------------------------";
    
    for (const auto& p : processes) {
        total_waiting += p.waiting_time;
        total_turnaround += p.turnaround_time;
        
        std::cout << "\n| " << std::setw(3) << p.pid << " | "
                  << std::setw(7) << p.arrival_time << " | "
                  << std::setw(5) << p.burst_time << " | "
                  << std::setw(8) << p.priority << " | "
                  << std::setw(6) << p.completion_time << " | "
                  << std::setw(10) << p.turnaround_time << " | "
                  << std::setw(7) << p.waiting_time << " |";
    }
    std::cout << "\n---------------------------------------------------------\n";
    
    std::cout << "Average Waiting Time: " << (total_waiting / processes.size()) << "\n";
    std::cout << "Average Turnaround Time: " << (total_turnaround / processes.size()) << "\n";
    // CPU Utilization calculation would need total time (max completion time) vs idle time
}

std::vector<Process> generateSampleProcesses(int count) {
    std::vector<Process> procs;
    // Example fixed small set for demo if needed
    procs = {
        {1, 0, 10, 1, 10},
        {2, 1, 5, 2, 5},
        {3, 2, 2, 3, 2}
    };
    return procs;
}

std::vector<int> generateSamplePages(int count, int max_page_id) {
    return {1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5};
}

}
