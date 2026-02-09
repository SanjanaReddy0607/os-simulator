#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <string>
#include "../scheduler/scheduler.h"

namespace Utils {
    struct DeadlockConfig {
        int num_resources;
        int num_processes;
        std::vector<int> available;
        std::vector<std::vector<int>> allocation;
        std::vector<std::vector<int>> max_claim;
    };

    // Reads processes from a file.
    std::vector<Process> parseProcesses(const std::string& filename);
    
    // Reads page references from a file
    std::pair<int, std::vector<int>> parseMemoryConfig(const std::string& filename);

    // Reads Deadlock configuration
    DeadlockConfig parseDeadlockConfig(const std::string& filename);
}

#endif // PARSER_H
