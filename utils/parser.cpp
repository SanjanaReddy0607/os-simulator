#include "parser.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <utility>

namespace Utils {

std::vector<Process> parseProcesses(const std::string& filename) {
    std::vector<Process> processes;
    std::ifstream file(filename);
    
    if (!file.is_open()) {
        std::cerr << "Warning: Could not open " << filename << ". Using default processes.\n";
        return {};
    }
    
    std::string line;
    bool in_proc_section = false;
    
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue; 
        
        if (line.find("[Processes]") != std::string::npos) {
            in_proc_section = true;
            continue;
        }
        if (line.find("[Memory]") != std::string::npos) {
            in_proc_section = false;
            continue;
        }
        
        if (in_proc_section) {
            std::stringstream ss(line);
            Process p;
            if (ss >> p.pid >> p.arrival_time >> p.burst_time >> p.priority) {
                p.reset(); 
                processes.push_back(p);
            }
        }
    }
    return processes;
}

std::pair<int, std::vector<int>> parseMemoryConfig(const std::string& filename) {
    std::ifstream file(filename);
    int frames = 3;
    std::vector<int> refs;
    
    if (!file.is_open()) {
         return {frames, {1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5}}; // Default
    }

    std::string line;
    bool in_mem_section = false;

    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        
        if (line.find("[Memory]") != std::string::npos) {
            in_mem_section = true;
            continue;
        }
        
        if (in_mem_section) {
            std::stringstream ss(line);
            // First line in section is frames
            if (line.find("Frames:") != std::string::npos) {
                std::string label;
                ss >> label >> frames;
            } else if (line.find("Refs:") != std::string::npos) {
                 std::string label;
                 ss >> label; // skip "Refs:"
                 int page;
                 while (ss >> page) {
                     refs.push_back(page);
                 }
            }
        }
    }
    
    return {frames, refs};
}

DeadlockConfig parseDeadlockConfig(const std::string& filename) {
    DeadlockConfig config;
    std::ifstream file(filename);
    
    if (!file.is_open()) return config; // Returns empty/default config

    std::string line;
    bool in_dl_section = false;
    
    // Temporary storage
    int res_count = 0;
    int proc_count = 0;

    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        
        if (line.find("[Deadlock]") != std::string::npos) {
            in_dl_section = true;
            continue;
        }
        
        if (in_dl_section) {
            std::stringstream ss(line);
            std::string temp;
            
            if (line.find("Resources:") != std::string::npos) {
                ss >> temp >> res_count;
                config.num_resources = res_count;
            }
            else if (line.find("Available:") != std::string::npos) {
                ss >> temp; // skip label
                int val;
                while (ss >> val) config.available.push_back(val);
            }
            else if (line.find("Processes:") != std::string::npos) {
                ss >> temp >> proc_count;
                config.num_processes = proc_count;
                // Resize matrices
                config.allocation.resize(proc_count, std::vector<int>(res_count));
                config.max_claim.resize(proc_count, std::vector<int>(res_count));
                
                // Read the matrix lines immediately following
                for(int i=0; i<proc_count; ++i) {
                    if(!std::getline(file, line)) break;
                    std::stringstream mss(line);
                    int pid;
                    mss >> pid; // skip PID column
                    
                    for(int r=0; r<res_count; ++r) mss >> config.allocation[i][r];
                    for(int r=0; r<res_count; ++r) mss >> config.max_claim[i][r];
                }
            }
        }
    }
    return config;
}

}
