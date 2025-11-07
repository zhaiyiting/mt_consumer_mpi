#include "job_processor.h"
#include <iostream>
#include <functional>

JobProcessor::JobProcessor(int numWorkers) 
    : numWorkers_(numWorkers), shutdown_(false), jobIdCounter_(0), activeJobs_(0) {
    initializeQueues();
}

void JobProcessor::workerThreadFunction(int workerId) {
    while (!shutdown_) {
        // 1. Push getJob event to queue A
        getJobEventsQueue_.push(std::make_shared<GetJobEvent>(workerId));
        
        // 2. Try to get job from queue C (retry every 10ms if empty)
        std::shared_ptr<Job> job;
        bool gotJob = false;
        while (!gotJob && !shutdown_) {
            if (jobObjectsQueue_.tryPop(job)) {
                gotJob = true;
            } else {
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
        }
        
        if (shutdown_) break;
        
        // 3. Process the job (may push addJobs events to queue B)
        job->process();
        
        // For demonstration, let's occasionally add new jobs
        if (job->getId() % 5 == 0) {
            finishAndAddEventsQueue_.push(std::make_shared<AddJobsEvent>(2));
        }
        
        // 4. Push finishJob event to queue B
        finishAndAddEventsQueue_.push(std::make_shared<FinishJobEvent>(workerId));
        
        // 5. Loop back to step 1
    }
}

void JobProcessor::workerThreadFunctionStatic(JobProcessor* processor, int workerId) {
    processor->workerThreadFunction(workerId);
}

JobProcessor::~JobProcessor() {
    stop();
}

void JobProcessor::initializeQueues() {
    // Queues are initialized in constructor
    // This method could be used for resetting queues if needed
}

void JobProcessor::startWorkerThreads() {
    for (int i = 0; i < numWorkers_; ++i) {
        workerThreads_.emplace_back(&JobProcessor::workerThreadFunctionStatic, this, i);
    }
}

void JobProcessor::runEventProcessingLoop() {
    while (!shutdown_) {
        // 1. Consume events from queue B until empty
        std::shared_ptr<IEvent> eventB;
        while (finishAndAddEventsQueue_.tryPop(eventB)) {
            // Process finishJob and addJobs events
            if (auto finishEvent = std::dynamic_pointer_cast<FinishJobEvent>(eventB)) {
                processFinishJobEvent(finishEvent);
            } else if (auto addEvent = std::dynamic_pointer_cast<AddJobsEvent>(eventB)) {
                processAddJobsEvent(addEvent);
            }
        }
        
        // 2. Consume events from queue A, call getJob function, push job to queue C
        std::shared_ptr<IEvent> eventA;
        if (getJobEventsQueue_.tryPop(eventA)) {
            if (auto getEvent = std::dynamic_pointer_cast<GetJobEvent>(eventA)) {
                processGetJobEvent(getEvent);
            }
            
            // After processing one getJob event, go back to step 1
            continue;
        }
        
        // Small delay to prevent busy waiting
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}



void JobProcessor::stop() {
    shutdown_ = true;
    
    // Wait for all worker threads to finish
    for (auto& thread : workerThreads_) {
        if (thread.joinable()) {
            thread.join();
        }
    }
}

void JobProcessor::processFinishJobEvent(const std::shared_ptr<FinishJobEvent>& event) {
    // Handle finish job event
    std::cout << "Worker " << event->getWorkerId() << " finished a job\n";
    --activeJobs_;
}

void JobProcessor::processAddJobsEvent(const std::shared_ptr<AddJobsEvent>& event) {
    // Handle add jobs event
    int count = event->getCount();
    std::cout << "Adding " << count << " new jobs\n";
    
    for (int i = 0; i < count; ++i) {
        int jobId = ++jobIdCounter_;
        jobObjectsQueue_.push(std::make_shared<Job>(jobId, 100));
        ++activeJobs_;
    }
}

void JobProcessor::processGetJobEvent(const std::shared_ptr<GetJobEvent>& event) {
    // Handle get job event by creating a job and pushing it to queue C
    std::cout << "Worker " << event->getWorkerId() << " requested a job\n";
    
    // Create a new job object and push it to jobObjectsQueue_
    int jobId = ++jobIdCounter_;
    auto job = std::make_shared<Job>(jobId, 100);
    jobObjectsQueue_.push(job);
    ++activeJobs_;
}