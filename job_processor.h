#pragma once

#include "event_system.h"
#include "job.h"
#include "thread_safe_queue.h"
#include <vector>
#include <thread>
#include <atomic>
#include <chrono>

class JobProcessor {
private:
    // Three queues as specified
    ThreadSafeQueue<std::shared_ptr<IEvent> > getJobEventsQueue_;      // Queue A
    ThreadSafeQueue<std::shared_ptr<IEvent> > finishAndAddEventsQueue_; // Queue B
    ThreadSafeQueue<std::shared_ptr<Job> > jobObjectsQueue_;           // Queue C
    
    // Worker threads
    std::vector<std::thread> workerThreads_;
    std::atomic<bool> shutdown_;
    int numWorkers_;
    
    // Job tracking
    std::atomic<int> jobIdCounter_;
    std::atomic<int> activeJobs_;

public:
    explicit JobProcessor(int numWorkers);
    ~JobProcessor();
    
    // Delete copy constructor and assignment operator
    JobProcessor(const JobProcessor&) = delete;
    JobProcessor& operator=(const JobProcessor&) = delete;
    
    // Master thread responsibilities
    void initializeQueues();
    void startWorkerThreads();
    void runEventProcessingLoop();
    
    // Worker thread responsibilities
    void workerThreadFunction(int workerId);
    static void workerThreadFunctionStatic(JobProcessor* processor, int workerId);

    
    // Utility methods
    void stop();
    
private:
    // Helper methods for event processing
    void processFinishJobEvent(const std::shared_ptr<FinishJobEvent>& event);
    void processAddJobsEvent(const std::shared_ptr<AddJobsEvent>& event);
    void processGetJobEvent(const std::shared_ptr<GetJobEvent>& event);
};