#pragma once

#include <chrono>
#include <thread>

class Job {
private:
    int id_;
    int duration_; // Simulated processing time in milliseconds

public:
    Job(int id, int duration = 100) : id_(id), duration_(duration) {}
    
    int getId() const { return id_; }
    int getDuration() const { return duration_; }
    
    // Simulate job processing
    void process() {
        // In a real implementation, this would do actual work
        std::this_thread::sleep_for(std::chrono::milliseconds(duration_));
    }
};