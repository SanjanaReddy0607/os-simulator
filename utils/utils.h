#ifndef UTILS_H
#define UTILS_H

#include <vector>
#include "../scheduler/scheduler.h"

namespace Utils {
    void calculateMetrics(std::vector<Process>& processes);
    void printMetrics(const std::vector<Process>& processes);
    
    // Helper to generate sample data if file input isn't used
    std::vector<Process> generateSampleProcesses(int count);
    std::vector<int> generateSamplePages(int count, int max_page_id);
}

#endif // UTILS_H
