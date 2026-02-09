#ifndef MEMORY_H
#define MEMORY_H

#include <vector>
#include <string>
#include <iostream>
#include <unordered_map>
#include <list>
#include <algorithm>
#include <set>

// Memory Management Interface
class MemoryManager {
protected:
    int total_frames;
    std::vector<int> reference_string;

public:
    MemoryManager(int frames, const std::vector<int>& refs) 
        : total_frames(frames), reference_string(refs) {}
    
    virtual ~MemoryManager() = default;
    virtual void simulate() = 0;
    virtual std::string getName() const = 0;
    
    struct Stats {
        int hits = 0;
        int faults = 0;
        double hit_ratio = 0.0;
    } stats;

    void printStats() const {
        std::cout << "\n[ " << getName() << " Statistics ]\n";
        std::cout << "Total Frames: " << total_frames << "\n";
        std::cout << "Total References: " << reference_string.size() << "\n";
        std::cout << "Hits: " << stats.hits << "\n";
        std::cout << "Faults: " << stats.faults << "\n";
        std::cout << "Hit Ratio: " << (stats.hits * 100.0 / reference_string.size()) << "%\n"; 
    }
};

// Algorithms
class FIFOMemory : public MemoryManager {
public:
    using MemoryManager::MemoryManager;
    void simulate() override;
    std::string getName() const override { return "FIFO Replacement"; }
};

class LRUMemory : public MemoryManager {
public:
    using MemoryManager::MemoryManager;
    void simulate() override;
    std::string getName() const override { return "LRU Replacement"; }
};

class OptimalMemory : public MemoryManager {
public:
    using MemoryManager::MemoryManager;
    void simulate() override;
    std::string getName() const override { return "Optimal Replacement"; }
};

#endif // MEMORY_H
