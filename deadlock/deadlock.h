#ifndef BANKER_H
#define BANKER_H

#include <vector>
#include <string>
#include <iostream>

class BankerAlgorithm {
    int num_processes;
    int num_resources;
    std::vector<std::vector<int>> allocation;
    std::vector<std::vector<int>> max_claim;
    std::vector<int> available;
    
public:
    BankerAlgorithm(int p, int r, 
                   const std::vector<std::vector<int>>& alloc,
                   const std::vector<std::vector<int>>& max,
                   const std::vector<int>& avail);
                   
    bool isSafeState();
    std::string getName() const { return "Banker's Algorithm"; }
};

#endif // BANKER_H
