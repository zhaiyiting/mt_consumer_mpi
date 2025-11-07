#pragma once

#include <memory>
#include <chrono>

// Base event class
class IEvent {
public:
    virtual ~IEvent() = default;
    virtual void process() = 0;
};

// Event types
enum class EventType {
    GET_JOB,
    FINISH_JOB,
    ADD_JOBS
};

// GetJob event - signals that a worker wants to get a job
class GetJobEvent : public IEvent {
private:
    int workerId_;

public:
    explicit GetJobEvent(int workerId) : workerId_(workerId) {}
    
    void process() override {
        // Processing handled by master thread
    }
    
    int getWorkerId() const { return workerId_; }
};

// FinishJob event - signals that a worker has finished processing a job
class FinishJobEvent : public IEvent {
private:
    int workerId_;

public:
    explicit FinishJobEvent(int workerId) : workerId_(workerId) {}
    
    void process() override {
        // Processing handled by master thread
    }
    
    int getWorkerId() const { return workerId_; }
};

// AddJobs event - signals that new jobs should be added
class AddJobsEvent : public IEvent {
private:
    int count_;

public:
    explicit AddJobsEvent(int count) : count_(count) {}
    
    void process() override {
        // Processing handled by master thread
    }
    
    int getCount() const { return count_; }
};