#include "deadlock.h"
#include <iostream>
#include <vector>

BankerAlgorithm::BankerAlgorithm(int p, int r, 
               const std::vector<std::vector<int>>& alloc,
               const std::vector<std::vector<int>>& max,
               const std::vector<int>& avail)
    : num_processes(p), num_resources(r), 
      allocation(alloc), max_claim(max), available(avail) {}

bool BankerAlgorithm::isSafeState() {
    std::vector<int> work = available;
    std::vector<bool> finish(num_processes, false);
    std::vector<int> safe_sequence;
    
    // Need[i][j] = Max[i][j] - Allocation[i][j]
    std::vector<std::vector<int>> need(num_processes, std::vector<int>(num_resources));
    for(int i=0; i<num_processes; ++i) {
        for(int j=0; j<num_resources; ++j) {
            need[i][j] = max_claim[i][j] - allocation[i][j];
        }
    }
    
    int count = 0;
    while (count < num_processes) {
        bool found = false;
        
        for (int p = 0; p < num_processes; ++p) {
            if (!finish[p]) {
                // Check if Need <= Work for all resources
                bool possible = true;
                for (int r = 0; r < num_resources; ++r) {
                    if (need[p][r] > work[r]) {
                        possible = false;
                        break;
                    }
                }
                
                if (possible) {
                    // Process can finish, release resources to Work
                    for (int r = 0; r < num_resources; ++r) {
                        work[r] += allocation[p][r];
                    }
                    safe_sequence.push_back(p);
                    finish[p] = true;
                    found = true;
                    count++;
                }
            }
        }
        
        // If we went through all processes and found none that could finish, we are stuck
        if (!found) {
             break;
        }
    }
    
    if (count < num_processes) {
        std::cout << "\n[DEADLOCK WARNING] System is in an UNSAFE state (Deadlock possible).\n";
        return false;
    } 
    
    std::cout << "\n[SAFE STATE] System is safe.\nSafe Sequence: < ";
    for (size_t i = 0; i < safe_sequence.size(); ++i) {
        std::cout << "P" << safe_sequence[i] << (i < safe_sequence.size()-1 ? ", " : " ");
    }
    std::cout << ">\n";
    
    return true;
}
