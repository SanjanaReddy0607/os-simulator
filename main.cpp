#include <iostream>
#include <vector>
#include <string>
#include <pthread.h>
#include <unistd.h>
#include <mutex>
#include <memory>

#include "scheduler/scheduler.h"
#include "memory/memory.h"
#include "utils/utils.h"
#include "utils/parser.h"
#include "deadlock/deadlock.h"

// Shared data and synchronization
pthread_mutex_t output_mutex;

struct SchedulerArgs {
    std::vector<Process> processes;
};

struct MemoryArgs {
    std::vector<int> references;
    int frames;
};

// Thread function for Scheduler
void* runScheduler(void* arg) {
    SchedulerArgs* args = (SchedulerArgs*)arg;
    
    std::vector<std::unique_ptr<Scheduler>> schedulers;
    schedulers.push_back(std::make_unique<FCFSScheduler>());
    schedulers.push_back(std::make_unique<SJFScheduler>());
    schedulers.push_back(std::make_unique<SRTFScheduler>());
    schedulers.push_back(std::make_unique<RoundRobinScheduler>(2)); // Quantum = 2

    for (const auto& scheduler : schedulers) {
        std::vector<Process> workload = args->processes;
        
        pthread_mutex_lock(&output_mutex);
        std::cout << "\n========================================\n";
        std::cout << "Starting Scheduler: " << scheduler->getName() << "\n";
        std::cout << "========================================\n";
        scheduler->schedule(workload);
        Utils::printMetrics(workload);
        pthread_mutex_unlock(&output_mutex);
        
        usleep(100000); 
    }
    
    return nullptr;
}

// Thread function for Memory Manager
void* runMemory(void* arg) {
    MemoryArgs* args = (MemoryArgs*)arg;
    
    std::vector<std::unique_ptr<MemoryManager>> managers;
    managers.push_back(std::make_unique<FIFOMemory>(args->frames, args->references));
    managers.push_back(std::make_unique<LRUMemory>(args->frames, args->references));
    managers.push_back(std::make_unique<OptimalMemory>(args->frames, args->references));

    for (const auto& manager : managers) {
        pthread_mutex_lock(&output_mutex);
        std::cout << "\n========================================\n";
        std::cout << "Starting Memory Simulation: " << manager->getName() << "\n";
        std::cout << "========================================\n";
        manager->simulate(); 
        pthread_mutex_unlock(&output_mutex);
        
        usleep(150000); 
    }
    
    return nullptr;
}

// Function to run Deadlock check (can be main thread or separate)
void runDeadlockCheck(const Utils::DeadlockConfig& config) {
    if (config.num_processes == 0 || config.num_resources == 0) {
        pthread_mutex_lock(&output_mutex);
        std::cout << "\n[Deadlock] No configuration found. Skipping check.\n";
        pthread_mutex_unlock(&output_mutex);
        return;
    }

    BankerAlgorithm banker(config.num_processes, config.num_resources, 
                          config.allocation, config.max_claim, config.available);
    
    pthread_mutex_lock(&output_mutex);
    std::cout << "\n========================================\n";
    std::cout << "Starting Deadlock Safety Check (Banker's Algorithm)\n";
    std::cout << "========================================\n";
    banker.isSafeState();
    pthread_mutex_unlock(&output_mutex);
}

int main(int argc, char* argv[]) {
    // Initialize mutex
    if (pthread_mutex_init(&output_mutex, nullptr) != 0) {
        std::cerr << "Mutex init failed\n";
        return 1;
    }

    std::string config_file = "config.txt";
    if (argc > 1) config_file = argv[1];

    std::cout << "Loading configuration from: " << config_file << "\n";

    // 1. Data Loading
    std::vector<Process> processes = Utils::parseProcesses(config_file);
    if (processes.empty()) {
        std::cerr << "No processes loaded. Exiting.\n";
        return 1;
    }
    
    auto [frames, page_refs] = Utils::parseMemoryConfig(config_file);
    auto deadlockConfig = Utils::parseDeadlockConfig(config_file);

    SchedulerArgs schedArgs = {processes};
    MemoryArgs memArgs = {page_refs, frames};

    pthread_t schedThread, memThread;

    std::cout << "Starting OS Simulator with Multithreading...\n";
    std::cout << "--------------------------------------------\n";

    // 2. Create threads
    if (pthread_create(&schedThread, nullptr, runScheduler, &schedArgs) != 0) {
        std::cerr << "Failed to create scheduler thread\n";
        return 1;
    }

    if (pthread_create(&memThread, nullptr, runMemory, &memArgs) != 0) {
        std::cerr << "Failed to create memory thread\n";
        return 1;
    }
    
    // 3. Run Deadlock check on main thread while others run
    usleep(50000); // Slight delay to interleave output
    runDeadlockCheck(deadlockConfig);

    // 4. Wait for completion
    pthread_join(schedThread, nullptr);
    pthread_join(memThread, nullptr);

    std::cout << "\nSimulation Completed.\n";

    pthread_mutex_destroy(&output_mutex);
    return 0;
}
