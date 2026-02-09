#include "memory.h"
#include <deque>
#include <iostream>

void FIFOMemory::simulate() {
    std::deque<int> frames;
    std::unordered_map<int, bool> in_memory;
    
    stats = {0, 0, 0.0};
    
    for (int page : reference_string) {
        if (in_memory.count(page)) {
            stats.hits++;
        } else {
            stats.faults++;
            if (frames.size() == total_frames) {
                int victim = frames.front();
                frames.pop_front();
                in_memory.erase(victim);
            }
            frames.push_back(page);
            in_memory[page] = true;
        }
    }
    
    printStats();
}
