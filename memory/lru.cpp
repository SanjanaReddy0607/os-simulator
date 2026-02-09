#include "memory.h"
#include <list>
#include <unordered_map>
#include <iostream>

void LRUMemory::simulate() {
    // List stores pages in order of access (recently used at front/back)
    // Let's us specific: Most recently used at FRONT. Least recently used at BACK.
    std::list<int> lru_list;
    // Map page -> iterator in list
    std::unordered_map<int, std::list<int>::iterator> page_map;
    
    stats = {0, 0, 0.0};
    
    for (int page : reference_string) {
        if (page_map.find(page) != page_map.end()) {
            stats.hits++;
            // Move to front (Most Recently Used)
            lru_list.erase(page_map[page]);
            lru_list.push_front(page);
            page_map[page] = lru_list.begin();
        } else {
            stats.faults++;
            if (lru_list.size() == total_frames) {
                // Remove LRU (Back of list)
                int victim = lru_list.back();
                lru_list.pop_back();
                page_map.erase(victim);
            }
            // Add new page to front
            lru_list.push_front(page);
            page_map[page] = lru_list.begin();
        }
    }
    
    printStats();
}
