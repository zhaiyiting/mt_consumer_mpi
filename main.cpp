#include "job_processor.h"
#include <iostream>
#include <thread>
#include <chrono>

int main() {
    std::cout << "Starting job processor with 4 worker threads...\n";
    
    // Create job processor with 4 worker threads
    JobProcessor processor(4);
    
    // No need to add initial jobs as they will be created on demand
    
    // Start worker threads
    processor.startWorkerThreads();
    
    // Run event processing loop in main thread (as master)
    processor.runEventProcessingLoop();
    
    std::cout << "Job processor stopped.\n";
    
    return 0;
}