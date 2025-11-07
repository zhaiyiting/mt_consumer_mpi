# Multi-threaded Job Processor

This is a C++11 implementation of a multi-threaded job processing system with the following architecture:

## Architecture

- **Queue A**: Contains getJob events
- **Queue B**: Contains finishJob and addJobs events
- **Queue C**: Contains job objects

### Master Thread Responsibilities
- Initialize the three queues
- Start N worker threads (number determined by constructor)
- Run event processing loop:
  1. Consume events from queue B until empty
  2. Consume events from queue A, call getJob function, push job to queue C, then go back to 1

### Worker Thread Responsibilities
1. Push getJob event to queue A
2. Try to get job from queue C (retry every 10ms if empty)
3. Process the job (may push addJobs events to queue B)
4. Push finishJob event to queue B
5. Loop back to step 1

## Building the Project

```bash
mkdir build
cd build
cmake ..
make
```

## Running the Application

```bash
./job_processor
```

## Running the Test

```bash
./test_job_processor
```

## Implementation Details

- Uses modern C++11 features
- Thread-safe queue implementation using mutexes and condition variables
- RAII principles for resource management
- Smart pointers for automatic memory management