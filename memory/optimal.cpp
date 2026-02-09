#include "memory.h"
#include <vector>
#include <algorithm>
#include <iostream>
#include <unordered_set>

void OptimalMemory::simulate() {
    std::vector<int> frames;
    stats = {0, 0, 0.0};
    
    for (size_t i = 0; i < reference_string.size(); ++i) {
        int page = reference_string[i];
        
        bool found = false;
        for (int f : frames) {
            if (f == page) {
                found = true;
                break;
            }
        }
        
        if (found) {
            stats.hits++;
        } else {
            stats.faults++;
            if (frames.size() < total_frames) {
                frames.push_back(page);
            } else {
                // Find victim: the page that will not be used for longest time
                int victim_idx = -1;
                int farthest_use = -1;
                
                for (int j = 0; j < frames.size(); ++j) {
                    int frame_page = frames[j];
                    int next_use = -1; // -1 means never used again
                    
                    for (size_t k = i + 1; k < reference_string.size(); ++k) {
                        if (reference_string[k] == frame_page) {
                            next_use = k;
                            break;
                        }
                    }
                    
                    if (next_use == -1) {
                        victim_idx = j;
                        break; // Found a page never used again, perfect victim
                    }
                    
                    if (next_use > farthest_use) {
                        farthest_use = next_use;
                        victim_idx = j;
                    }
                }
                
                if (victim_idx == -1) victim_idx = 0; // Should not happen if frames > 0
                frames[victim_idx] = page;
            }
        }
    }
    
    printStats();
}
