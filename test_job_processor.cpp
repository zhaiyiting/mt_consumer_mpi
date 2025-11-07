#include "job_processor.h"
#include <iostream>
#include <thread>
#include <chrono>

int main() {
    std::cout << "Testing JobProcessor...\n";
    
    // Create job processor with 2 worker threads
    JobProcessor processor(2);
    
    // No need to add initial jobs as they will be created on demand
    
    // Start worker threads
    processor.startWorkerThreads();
    
    // Run event processing loop in main thread (as master)
    processor.runEventProcessingLoop();
    
    std::cout << "Test completed successfully.\n";
    
    return 0;
}